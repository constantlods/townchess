import { describe, it, expect } from 'vitest';
import { winPercent, moveAccuracy, gameAccuracy, ACCURACY_VERSION, type Score } from '../src/index';

const cp = (value: number): Score => ({ kind: 'cp', value });

describe('accuracy (Lichess formula, ' + ACCURACY_VERSION + ')', () => {
  it('win percent: 50 at equality, symmetric, mates are 0/100', () => {
    expect(winPercent(cp(0))).toBe(50);
    expect(winPercent(cp(300)) + winPercent(cp(-300))).toBeCloseTo(100, 9);
    expect(winPercent({ kind: 'mate', value: 3 })).toBe(100);
    expect(winPercent({ kind: 'mate', value: -2 })).toBe(0);
    expect(winPercent({ kind: 'mate', value: 0 })).toBe(0);
  });

  it('move accuracy: 100 without loss, falls with the win-percent drop, never below 0', () => {
    expect(moveAccuracy(60, 60)).toBe(100);
    expect(moveAccuracy(60, 70)).toBe(100);
    expect(moveAccuracy(60, 55)).toBeGreaterThan(moveAccuracy(60, 40));
    expect(moveAccuracy(100, 0)).toBe(0);
  });

  it('game accuracy: a flat game is ~100 for both; a side that throws a won game scores lower', () => {
    const flat = gameAccuracy(Array.from({ length: 21 }, () => cp(20)));
    expect(flat.w).toBeGreaterThan(99);
    expect(flat.b).toBeGreaterThan(99);
    // white is +3 then blunders to -5 at its 6th move (position 10 -> 11), black is perfect
    const evals = Array.from({ length: 21 }, (_, i) => cp(i <= 10 ? 300 : -500));
    const a = gameAccuracy(evals);
    expect(a.w!).toBeLessThan(80);
    expect(a.b!).toBeGreaterThan(99);
    expect(gameAccuracy([cp(0)])).toEqual({ w: null, b: null });
    expect(gameAccuracy([cp(0), cp(0)], 'b')).toEqual({ w: null, b: 100 });
  });
});
