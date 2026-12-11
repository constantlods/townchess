import type { Score } from './engineService.js';

/**
 * Accuracy (post-game review), after Lichess's published method (lila `AccuracyPercent`, 2022):
 *
 *   winPercent(cp)     = 50 + 50 * (2 / (1 + exp(-0.00368208 * cp)) - 1)          cp from the mover's side, mate = +/-100 %
 *   moveAccuracy       = 103.1668100711649 * exp(-0.04354415386753951 * (wpBefore - wpAfter)) - 3.166924740191411 + 1
 *                        clamped to [0, 100] (the +1 is Lichess's "uncertainty bonus" for imperfect analysis)
 *   gameAccuracy(side) = (volatilityWeightedMean(moveAccuracies) + harmonicMean(moveAccuracies)) / 2
 *
 * The volatility weight of a move is the standard deviation of the White win percents in a sliding window
 * (window = clamp(plies / 10, 2, 8) positions), clamped to [0.5, 12], as Lichess does. Harmonic mean: a move with
 * 0 % accuracy counts as 0.1 % so one hopeless move does not make the whole game 0.
 *
 * Like the move-classification thresholds, these constants are Lichess's fit to Lichess games, NOT validated for
 * TownChess; ACCURACY_VERSION is sent with every review so stored numbers stay traceable.
 */
export const ACCURACY_VERSION = 'lichess-2022';

const clamp = (x: number, lo: number, hi: number) => Math.max(lo, Math.min(hi, x));

/** Win percent in [0, 100] for the side whose point of view `s` is in. */
export function winPercent(s: Score): number {
  if (s.kind === 'mate') return s.value > 0 ? 100 : 0; // mate 0: that side is mated
  const cp = clamp(s.value, -1000, 1000);
  return 50 + 50 * (2 / (1 + Math.exp(-0.00368208 * cp)) - 1);
}

/** Accuracy of one move from the mover's win percent before and after it. */
export function moveAccuracy(wpBefore: number, wpAfter: number): number {
  if (wpAfter >= wpBefore) return 100;
  const raw = 103.1668100711649 * Math.exp(-0.04354415386753951 * (wpBefore - wpAfter)) - 3.166924740191411 + 1;
  return clamp(raw, 0, 100);
}

const mean = (xs: number[]) => xs.reduce((a, b) => a + b, 0) / xs.length;
const stdDev = (xs: number[]) => { const m = mean(xs); return Math.sqrt(mean(xs.map((x) => (x - m) ** 2))); };

/**
 * Per-side game accuracy. `whiteScores[i]` is the evaluation of position i (0 = start, n = after the last move) from
 * White's point of view; `firstMover` is the side to move in position 0. Returns null for a side with no moves.
 */
export function gameAccuracy(whiteScores: readonly Score[], firstMover: 'w' | 'b' = 'w'): { w: number | null; b: number | null } {
  const wp = whiteScores.map(winPercent);
  const moves = wp.length - 1;
  if (moves < 1) return { w: null, b: null };
  const win = clamp(Math.floor(moves / 10), 2, 8);
  const windows: number[][] = [];
  for (let i = 0; i < Math.min(win, wp.length) - 2; i++) windows.push(wp.slice(0, win));
  for (let i = 0; i + win <= wp.length; i++) windows.push(wp.slice(i, i + win));
  while (windows.length < moves) windows.push(wp.slice(-win)); // short games: fewer positions than the window
  const weights = windows.map((w) => clamp(stdDev(w), 0.5, 12));
  const per: Record<'w' | 'b', { acc: number; weight: number }[]> = { w: [], b: [] };
  for (let i = 0; i < moves; i++) {
    const side: 'w' | 'b' = (i % 2 === 0) === (firstMover === 'w') ? 'w' : 'b';
    const before = side === 'w' ? wp[i] : 100 - wp[i];
    const after = side === 'w' ? wp[i + 1] : 100 - wp[i + 1];
    per[side].push({ acc: moveAccuracy(before, after), weight: weights[i] });
  }
  const side = (xs: { acc: number; weight: number }[]) => {
    if (!xs.length) return null;
    const wm = xs.reduce((a, x) => a + x.acc * x.weight, 0) / xs.reduce((a, x) => a + x.weight, 0);
    const hm = xs.length / xs.reduce((a, x) => a + 1 / Math.max(x.acc, 0.1), 0);
    return Math.round(((wm + hm) / 2) * 10) / 10;
  };
  return { w: side(per.w), b: side(per.b) };
}
