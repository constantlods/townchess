import { describe, it, expect, afterEach } from 'vitest';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import http from 'node:http';
import type { AddressInfo } from 'node:net';
import { fileURLToPath } from 'node:url';
import WebSocket from 'ws';
import { ClientMessage, ServerMessageSchema, GameCore, type ServerMessage, type MoveRecord } from '@hc/shared';
import type { Score } from '@hc/learning';
import { discoverUciEngine, type UciCommand } from '../src/uciEngine';
import { analyseGame, reviewBudgetFromEnv, DEFAULT_REVIEW_BUDGET, type Evaluator } from '../src/review';
import { Hub } from '../src/hub';
import { PlayerStore } from '../src/players';

const FAKE = path.join(path.dirname(fileURLToPath(import.meta.url)), 'fixtures/fake-uci.mjs');
const START = 'rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1';
const fake = (mode: string): UciCommand => { const d = fs.mkdtempSync(path.join(os.tmpdir(), 'tc-rev-')); return { path: process.execPath, args: [FAKE, mode, path.join(d, 's'), path.join(d, 'l')] }; };
const cleanups: (() => unknown)[] = [];
afterEach(async () => { for (const c of cleanups.splice(0)) await c(); });

/** Scholar's mate: 1.e4 e5 2.Qh5 Nc6 3.Bc4 Nf6?? 4.Qxf7#. */
const SCHOLAR = ['e2e4', 'e7e5', 'd1h5', 'b8c6', 'f1c4', 'g8f6', 'h5f7'];
function history(moves: string[], startFen = START): MoveRecord[] {
  const g = new GameCore({ timeControl: { initialMs: 300_000, incrementMs: 0 }, startFen });
  g.start(0);
  moves.forEach((m, i) => { const r = g.move(g.turn, { from: m.slice(0, 2), to: m.slice(2, 4), promotion: m[4] as never }, i + 1); if (!r.ok) throw new Error(m); });
  return g.snapshot(100).history;
}

describe('analyseGame (scripted evaluator)', () => {
  it('scholar\'s mate: Nf6 allows mate (blunder), Qxf7# is best, the mated position is never sent to the engine', async () => {
    // side-to-move scores per position 0..6 (7 = checkmate, terminal)
    const stm: Score[] = [
      { kind: 'cp', value: 30 }, { kind: 'cp', value: -30 }, { kind: 'cp', value: 30 }, { kind: 'cp', value: 5 },
      { kind: 'cp', value: -5 }, { kind: 'cp', value: -10 }, { kind: 'mate', value: 1 },
    ];
    const best = ['e2e4', 'e7e5', 'b1c3', 'g7g6', 'f1c4', 'g7g6', 'h5f7'];
    const calls: number[] = [];
    const evaluate: Evaluator = async (sf, moves) => { expect(sf).toBe(START); calls.push(moves.length); return { scoreStm: stm[moves.length], bestMove: best[moves.length], depth: 10 }; };
    const progress: string[] = [];
    const r = await analyseGame(START, history(SCHOLAR), evaluate, { depth: 10 }, (d, t) => progress.push(`${d}/${t}`));
    expect(calls).toEqual([0, 1, 2, 3, 4, 5, 6]);
    expect(progress).toEqual(['1/8', '2/8', '3/8', '4/8', '5/8', '6/8', '7/8', '8/8']);
    expect(r.plies.map((p) => p.classification)).toEqual(['best', 'best', 'good', 'best', 'best', 'blunder', 'best']);
    expect(r.plies[5]).toMatchObject({ ply: 6, color: 'b', san: 'Nf6', bestUci: 'g7g6', bestSan: 'g6', evalBefore: { kind: 'cp', value: 10 }, evalAfter: { kind: 'mate', value: 1 } });
    expect(r.plies[6]).toMatchObject({ san: 'Qxf7#', evalAfter: { kind: 'mate', value: 0 } });
    expect(r.plies[2].bestSan).toBe('Nc3');
    expect(r.accuracy.w!).toBeGreaterThan(r.accuracy.b!);
    expect(r.thresholdsVersion).toBe('provisional-2026-10-03');
    expect(r.provisional).toBe(true);
  });

  it('an engine move the rules refuse is reported as no best move; stalemate is scored 0 without the engine', async () => {
    const stale = '7k/5Q2/5K2/8/8/8/8/8 w - - 0 1';
    const h = history(['f7g6'], stale); // Qg6: black king h8 has no moves and is not in check -> stalemate
    const calls: string[] = [];
    const r = await analyseGame(stale, h, async (_sf, _m, pos) => { calls.push(pos); return { scoreStm: { kind: 'cp', value: 900 }, bestMove: 'e2e5', depth: 5 }; });
    expect(calls).toEqual([stale]);
    expect(r.plies[0]).toMatchObject({ bestUci: null, bestSan: null, evalAfter: { kind: 'cp', value: 0 }, classification: 'blunder' });
  });

  it('budget from env, clamped; defaults otherwise', () => {
    expect(reviewBudgetFromEnv({})).toEqual(DEFAULT_REVIEW_BUDGET);
    expect(reviewBudgetFromEnv({ TC_REVIEW_DEPTH: '99', TC_REVIEW_MOVETIME_MS: '5' })).toEqual({ depth: 30, movetimeMs: 20 });
  });
});

// ── protocol, through a real hub ──
class Client {
  ws: WebSocket;
  inbox: ServerMessage[] = [];
  constructor(url: string) {
    this.ws = new WebSocket(url);
    this.ws.on('message', (d) => {
      const m = JSON.parse(String(d)) as ServerMessage;
      if (!ServerMessageSchema.safeParse(m).success) throw new Error(`schema violation in ${m.type}`);
      this.inbox.push(m);
    });
  }
  open() { return new Promise<void>((r) => this.ws.once('open', () => r())); }
  send(m: object) { this.ws.send(JSON.stringify(m)); }
  async next<T extends ServerMessage['type']>(type: T, pred: (m: Extract<ServerMessage, { type: T }>) => boolean = () => true, timeoutMs = 10_000) {
    const t0 = Date.now();
    for (;;) {
      const i = this.inbox.findIndex((m) => m.type === type && pred(m as never));
      if (i >= 0) return this.inbox.splice(i, 1)[0] as Extract<ServerMessage, { type: T }>;
      if (Date.now() - t0 > timeoutMs) throw new Error('timeout waiting for ' + type);
      await new Promise((r) => setTimeout(r, 10));
    }
  }
}

async function startHub(uciEngine: UciCommand | null, review = { depth: 8, movetimeMs: 100 }, reviewLimits = {}) {
  const server = http.createServer();
  const hub = new Hub(server, new PlayerStore(null), '/ws', { uciEngine, review, reviewLimits, league: { log: () => {}, searchGraceMs: 200, stopGraceMs: 200 } });
  hub.aiMinThinkMs = 0;
  await new Promise<void>((r) => server.listen(0, r));
  const c = new Client(`ws://127.0.0.1:${(server.address() as AddressInfo).port}/ws`);
  await c.open();
  cleanups.push(() => { c.ws.close(); hub.close(); server.close(); });
  c.send({ type: 'HELLO', username: 'REVIEWER' });
  const token = (await c.next('WELCOME')).token;
  const url = `ws://127.0.0.1:${(server.address() as AddressInfo).port}/ws`;
  /** A second connection with the same identity (a reconnect). */
  const reconnect = async () => {
    const c2 = new Client(url);
    await c2.open();
    cleanups.push(() => c2.ws.close());
    c2.send({ type: 'HELLO', token });
    await c2.next('WELCOME');
    return c2;
  };
  return { hub, c, reconnect };
}

/** Human plays e4 against the house engine, then resigns: a finished 2-ply game. */
async function shortGame(c: Client) {
  c.send({ type: 'CREATE_AI_GAME', level: 'novice', color: 'w', timeControl: 'untimed' });
  const j = await c.next('GAME_JOINED');
  c.send({ type: 'MOVE', gameId: j.state.id, seq: 1, from: 'e2', to: 'e4', ply: 0 });
  await c.next('GAME_STATE_UPDATED', (m) => m.state.moveHistory.length === 2);
  return j.state.id;
}

/** A finished game: `plies` moves (human first, then the house engine), then resignation. */
async function finishedGame(c: Client, plies = 2) {
  c.send({ type: 'CREATE_AI_GAME', level: 'novice', color: 'w', timeControl: 'untimed' });
  const j = await c.next('GAME_JOINED');
  let st = j.state;
  while (st.moveHistory.length < plies) {
    const mv = st.legalMoves[0];
    const n = st.moveHistory.length;
    c.send({ type: 'MOVE', gameId: st.id, seq: n + 1, from: mv.slice(0, 2), to: mv.slice(2, 4), promotion: mv[4], ply: n });
    st = (await c.next('GAME_STATE_UPDATED', (m) => m.state.moveHistory.length >= n + 2 || m.state.status !== 'active')).state;
    if (st.status !== 'active') break;
  }
  c.send({ type: 'RESIGN', gameId: st.id });
  await c.next('GAME_STATE_UPDATED', (m) => m.state.status === 'resigned');
  c.inbox.length = 0;
  return st.id;
}

describe('REVIEW_REQUEST protocol', () => {
  it('client schema accepts REVIEW_REQUEST', () => {
    expect(ClientMessage.safeParse({ type: 'REVIEW_REQUEST', gameId: 'GAME-0A1B2C' }).success).toBe(true);
    expect(ClientMessage.safeParse({ type: 'REVIEW_REQUEST' }).success).toBe(false);
  });

  it('round trip with a (fake) UCI engine: refused while active, then progress per position and a schema-valid result', async () => {
    const { c } = await startHub(fake('legal'));
    const gameId = await shortGame(c);
    c.send({ type: 'REVIEW_REQUEST', gameId });
    expect((await c.next('ERROR')).code).toBe('review_not_allowed');
    c.send({ type: 'RESIGN', gameId });
    await c.next('GAME_STATE_UPDATED', (m) => m.state.status === 'resigned');
    c.send({ type: 'REVIEW_REQUEST', gameId });
    const res = await c.next('REVIEW_RESULT');
    const prog = c.inbox.filter((m) => m.type === 'REVIEW_PROGRESS');
    expect(prog.map((m) => m.type === 'REVIEW_PROGRESS' && `${m.done}/${m.total}`)).toEqual(['1/3', '2/3', '3/3']);
    expect(res).toMatchObject({ gameId, engine: 'FakeUCI 1.0', review: { startFen: START, depth: 8, movetimeMs: 100 } });
    expect(res.review.plies).toHaveLength(2);
    expect(res.review.plies[0]).toMatchObject({ ply: 1, color: 'w', san: 'e4', uci: 'e2e4', bestUci: 'a2a3', bestSan: 'a3' });
    // a repeated request on the same socket sends nothing new; another connection gets the cached result once
    c.inbox.length = 0;
    c.send({ type: 'REVIEW_REQUEST', gameId });
    c.send({ type: 'PING', t: 1 });
    await c.next('PONG');
    expect(c.inbox.filter((m) => m.type === 'REVIEW_RESULT' || m.type === 'REVIEW_PROGRESS')).toEqual([]);
  }, 20_000);

  it('a reconnected socket gets the cached result once, without a new analysis', async () => {
    const { c, hub, reconnect } = await startHub(fake('legal'));
    const gameId = await finishedGame(c);
    c.send({ type: 'REVIEW_REQUEST', gameId });
    const first = await c.next('REVIEW_RESULT');
    const c2 = await reconnect();
    c2.send({ type: 'REVIEW_REQUEST', gameId });
    expect((await c2.next('REVIEW_RESULT')).review).toEqual(first.review);
    expect(c2.inbox.some((m) => m.type === 'REVIEW_PROGRESS')).toBe(false);
    expect(hub.reviewJobs.size).toBe(0);
  }, 20_000);

  it('review errors carry the gameId (the client ignores errors about another game)', async () => {
    const { c } = await startHub(null);
    c.send({ type: 'REVIEW_REQUEST', gameId: 'GAME-FFFFFF' });
    expect(await c.next('ERROR')).toMatchObject({ code: 'not_found', gameId: 'GAME-FFFFFF' });
    const gameId = await finishedGame(c);
    c.send({ type: 'REVIEW_REQUEST', gameId });
    expect(await c.next('ERROR')).toMatchObject({ code: 'engine_unavailable', gameId });
  });

  it('one running review per player; long games are refused; a job past its time budget fails', async () => {
    const { c } = await startHub(fake('slow'), { depth: 8, movetimeMs: 1000 }, { maxPlies: 3 });
    const g1 = await finishedGame(c);
    const g2 = await finishedGame(c);
    c.send({ type: 'REVIEW_REQUEST', gameId: g1 });
    await c.next('REVIEW_PROGRESS', (m) => m.gameId === g1);
    c.send({ type: 'REVIEW_REQUEST', gameId: g2 });
    expect(await c.next('ERROR')).toMatchObject({ code: 'busy', gameId: g2 });
    await c.next('REVIEW_RESULT', (m) => m.gameId === g1);
    const long = await finishedGame(c, 4);
    c.send({ type: 'REVIEW_REQUEST', gameId: long });
    expect(await c.next('ERROR')).toMatchObject({ code: 'review_not_allowed', gameId: long });

    const t = await startHub(fake('slow'), { depth: 8, movetimeMs: 1000 }, { maxJobMs: 100 });
    const g = await finishedGame(t.c);
    t.c.send({ type: 'REVIEW_REQUEST', gameId: g });
    expect(await t.c.next('ERROR', () => true, 5000)).toMatchObject({ code: 'review_failed', gameId: g });
  }, 30_000);

  it('a job nobody listens to is cancelled: disconnect, leave, rematch; close() aborts running jobs', async () => {
    for (const how of ['disconnect', 'leave', 'rematch', 'close'] as const) {
      const { c, hub } = await startHub(fake('slow'), { depth: 8, movetimeMs: 1000 });
      const gameId = await finishedGame(c);
      c.send({ type: 'REVIEW_REQUEST', gameId });
      await c.next('REVIEW_PROGRESS');
      const [job] = [...hub.reviewJobs];
      expect(job.aborted).toBe(false);
      if (how === 'disconnect') c.ws.close();
      else if (how === 'leave') c.send({ type: 'LEAVE_GAME', gameId });
      else if (how === 'rematch') c.send({ type: 'REMATCH', gameId });
      else hub.close();
      const t0 = Date.now();
      while (!job.aborted && Date.now() - t0 < 2000) await new Promise((r) => setTimeout(r, 10));
      expect(job.aborted, how).toBe(true);
      while (hub.reviewJobs.size && Date.now() - t0 < 2000) await new Promise((r) => setTimeout(r, 10));
      expect(hub.reviewJobs.size, how).toBe(0); // the engine was killed, not left to finish the game
      expect(c.inbox.some((m) => m.type === 'REVIEW_RESULT' || (m.type === 'ERROR' && m.code === 'review_failed')), how).toBe(false);
    }
  }, 30_000);

  it('no engine: a clear engine_unavailable error, immediately', async () => {
    const { c } = await startHub(null);
    const gameId = await shortGame(c);
    c.send({ type: 'RESIGN', gameId });
    await c.next('GAME_STATE_UPDATED', (m) => m.state.status === 'resigned');
    c.send({ type: 'REVIEW_REQUEST', gameId });
    expect((await c.next('ERROR', () => true, 2000)).code).toBe('engine_unavailable');
    c.send({ type: 'REVIEW_REQUEST', gameId: 'GAME-FFFFFF' });
    expect((await c.next('ERROR')).code).toBe('not_found');
  });

  it('a hung engine ends in review_failed (never a hang), and the review can be asked again', async () => {
    const { c, hub } = await startHub(fake('hang'), { depth: 8, movetimeMs: 50 });
    const gameId = await shortGame(c);
    c.send({ type: 'RESIGN', gameId });
    await c.next('GAME_STATE_UPDATED', (m) => m.state.status === 'resigned');
    c.send({ type: 'REVIEW_REQUEST', gameId });
    expect((await c.next('ERROR', () => true, 5000)).code).toBe('review_failed');
    hub.reviewBudget = { depth: 8, movetimeMs: 50 };
    c.send({ type: 'REVIEW_REQUEST', gameId });
    expect((await c.next('ERROR', () => true, 5000)).code).toBe('review_failed'); // a retry starts a fresh job
  }, 20_000);
});

// Real engine: runs only when TC_STOCKFISH points at an executable.
const REAL = process.env.TC_STOCKFISH && discoverUciEngine({ env: process.env, dataDir: null, coreDir: null });
describe.skipIf(!REAL)('review with a real Stockfish (TC_STOCKFISH)', () => {
  it('scholar\'s mate: Nf6 is a blunder, Qxf7# best, White more accurate', async () => {
    const { UciEngine } = await import('../src/uciEngine');
    const eng = new UciEngine(REAL as UciCommand);
    cleanups.push(() => eng.quit());
    await eng.start();
    await eng.setOptions({ Threads: 1, Hash: 16 });
    const r = await analyseGame(START, history(SCHOLAR), async (sf, moves, pos) => {
      const a = await eng.analyse(sf, { depth: 12, movetimeMs: 500 }, moves, pos);
      return { scoreStm: a.lines[0]?.scoreStm ?? null, bestMove: a.bestMove, depth: a.depth };
    }, { depth: 12, movetimeMs: 500 });
    expect(r.plies[5].classification).toBe('blunder');
    expect(r.plies[5].evalAfter).toEqual({ kind: 'mate', value: 1 });
    expect(r.plies[6].classification).toBe('best');
    expect(r.plies[0].classification).not.toBe('blunder');
    expect(r.accuracy.w!).toBeGreaterThan(r.accuracy.b!);
  }, 30_000);
});
