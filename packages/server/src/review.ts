/**
 * Post-game review (protocol REVIEW_REQUEST -> REVIEW_PROGRESS* -> REVIEW_RESULT).
 *
 * Read-only: the review replays a FINISHED game's recorded moves through the rules (@hc/shared) and asks a UCI engine
 * (Stockfish, separate process) to evaluate every position at a fixed budget. It never touches the live room, move
 * acceptance or the rules; the engine only supplies numbers, and its best move is converted to SAN by ChessRules (an
 * engine move the rules refuse is reported as no best move).
 *
 * Per ply: evaluation before/after (White's point of view), the engine's best move in the position before the move,
 * and a classification from @hc/learning classifyMove (PROVISIONAL thresholds, version string sent along). Per side:
 * accuracy (@hc/learning gameAccuracy, Lichess's formula, ACCURACY_VERSION).
 */
import { ChessRules, type MoveRecord } from '@hc/shared';
import { classifyMove, negateScore, toWhitePov, gameAccuracy, ACCURACY_VERSION, PROVISIONAL_THRESHOLDS, type Score, type MoveClass } from '@hc/learning';

/** Search budget per position. Defaults: depth 14, capped at 300 ms (env TC_REVIEW_DEPTH / TC_REVIEW_MOVETIME_MS). */
export interface ReviewBudget { depth?: number; movetimeMs?: number }
export const DEFAULT_REVIEW_BUDGET: Required<ReviewBudget> = { depth: 14, movetimeMs: 300 };
export function reviewBudgetFromEnv(env: NodeJS.ProcessEnv = process.env): ReviewBudget {
  const num = (v: string | undefined, d: number, lo: number, hi: number) => {
    const n = Number(v);
    return v !== undefined && v !== '' && Number.isFinite(n) ? Math.max(lo, Math.min(hi, Math.round(n))) : d;
  };
  return { depth: num(env.TC_REVIEW_DEPTH, DEFAULT_REVIEW_BUDGET.depth, 1, 30), movetimeMs: num(env.TC_REVIEW_MOVETIME_MS, DEFAULT_REVIEW_BUDGET.movetimeMs, 20, 10_000) };
}

/** One engine evaluation: score from the side to move, best move (UCI) or null. */
export interface PositionEval { scoreStm: Score | null; bestMove: string | null; depth: number }
/** Evaluate the position reached from `startFen` after `moves` (`positionFen` is that position). */
export type Evaluator = (startFen: string, moves: readonly string[], positionFen: string) => Promise<PositionEval>;

export interface ReviewPly {
  ply: number;
  color: 'w' | 'b';
  san: string;
  uci: string;
  fenAfter: string;
  /** Evaluation before / after the move, White's point of view. */
  evalBefore: Score;
  evalAfter: Score;
  /** The engine's best move in the position before this move. */
  bestUci: string | null;
  bestSan: string | null;
  classification: MoveClass;
  cpLoss: number;
  winChanceLoss: number;
}

export interface ReviewResult {
  startFen: string;
  depth: number | null;
  movetimeMs: number | null;
  thresholdsVersion: string;
  accuracyVersion: string;
  provisional: boolean;
  accuracy: { w: number | null; b: number | null };
  plies: ReviewPly[];
}

const uciOf = (m: Pick<MoveRecord, 'from' | 'to' | 'promotion'>) => m.from + m.to + (m.promotion ?? '');

/** Evaluation of a position with no legal moves: mate 0 (checkmated side to move) or 0 (stalemate). Null otherwise. */
function terminalScore(fen: string): Score | null {
  const r = new ChessRules(fen);
  if (r.allLegalMoves().length > 0) return null;
  return r.inCheck() ? { kind: 'mate', value: 0 } : { kind: 'cp', value: 0 };
}

/** SAN of a UCI move in `fen`, or null if the rules refuse it. */
function sanOf(fen: string, uci: string | null): string | null {
  if (!uci) return null;
  const r = new ChessRules(fen);
  return r.tryMove({ from: uci.slice(0, 2), to: uci.slice(2, 4), promotion: (uci[4] as never) || undefined })?.san ?? null;
}

/**
 * Analyse a recorded game. `history` is the game's moveHistory (as in GameStateDTO). `onProgress(done, total)` fires
 * after each position (total = plies + 1). Throws if the evaluator throws (caller reports review_failed).
 */
export async function analyseGame(startFen: string, history: readonly MoveRecord[], evaluate: Evaluator, budget: ReviewBudget = DEFAULT_REVIEW_BUDGET,
  onProgress: (done: number, total: number) => void = () => {}): Promise<ReviewResult> {
  const fens = [startFen, ...history.map((m) => m.fenAfter)];
  const ucis = history.map(uciOf);
  const total = fens.length;
  const evals: { stm: Score; best: string | null }[] = [];
  for (let i = 0; i < fens.length; i++) {
    const term = terminalScore(fens[i]);
    if (term) evals.push({ stm: term, best: null });
    else {
      const e = await evaluate(startFen, ucis.slice(0, i), fens[i]);
      evals.push({ stm: e.scoreStm ?? { kind: 'cp', value: 0 }, best: e.bestMove });
    }
    onProgress(i + 1, total);
  }
  const stmOf = (fen: string): 'w' | 'b' => (fen.split(' ')[1] === 'b' ? 'b' : 'w');
  const white = evals.map((e, i) => toWhitePov(e.stm, stmOf(fens[i])));
  const plies: ReviewPly[] = history.map((m, k) => {
    const c = classifyMove({ before: evals[k].stm, after: negateScore(evals[k + 1].stm), playedIsBest: evals[k].best === ucis[k] });
    const bestSan = sanOf(fens[k], evals[k].best);
    return {
      ply: k + 1, color: stmOf(fens[k]), san: m.san, uci: ucis[k], fenAfter: m.fenAfter,
      evalBefore: white[k], evalAfter: white[k + 1],
      bestUci: bestSan ? evals[k].best : null, bestSan,
      classification: c.label, cpLoss: Math.round(c.cpLoss), winChanceLoss: Math.round(c.winChanceLoss * 1000) / 1000,
    };
  });
  return {
    startFen, depth: budget.depth ?? null, movetimeMs: budget.movetimeMs ?? null,
    thresholdsVersion: PROVISIONAL_THRESHOLDS.version, accuracyVersion: ACCURACY_VERSION, provisional: PROVISIONAL_THRESHOLDS.status !== 'validated',
    // White-POV `mate 0` (checkmate on the board) loses who was mated; for accuracy it becomes a win for the mating side.
    accuracy: gameAccuracy(white.map((w, i) => (w.kind === 'mate' && w.value === 0 ? { kind: 'mate', value: stmOf(fens[i]) === 'b' ? 1 : -1 } : w)), stmOf(startFen)), plies,
  };
}
