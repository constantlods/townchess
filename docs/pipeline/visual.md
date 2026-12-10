# Visual judge report (stage 2)

Latest: **run 14 (2026-12-10, `a9a5b6d`)**: average **7.00** (run 13 7.07, -1 row-point); every row >= 6; **V3 met (exactly)**; V4, V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00.

# Run 14 (2026-12-10): judge re-score after C16

Branch `chore/game-studios-framework`, build `a9a5b6d` (C16 merged; `946f345`, a later edge-band fix, is **not** in this
evidence). No build PC used. Evidence: `docs/graphics/judge/run14-*.jpg` (1920x1080; all coordinates below are in these),
same views as run 13; `kingb` now captured on the game path. **Main and Black rows are scored from the game-path frames**
(TSR 90 %); `main`/`main-gp` are a different position from run 13. Mean luma difference vs run 13: neartable 8.9, hands
3.1, seatL/topL 3.0, seatR 2.3 (changed); clipboard 0.8, opponent 0.9, watch 0.9, watch2 0.5, kingb 1.1, board 1.2,
pieces 1.2, gown 1.5, ann-close 1.9 (small, but gown and ann-close changed visibly).

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.57 | 93.1 | 1.439 | 1.661 | **11.68** (run 13 11.67) |
| Main, full res | 28.56 | 93.2 | 1.440 | 1.663 | 11.94 (run 13 11.95) |
| Black, game path | 27.41 | 90.4 | 1.442 | 1.655 | **11.40** (run 13 11.41) |
| Black, full res | 27.18 | 89.5 | 1.443 | 1.656 | 11.55 (run 13 11.66) |

r/g now matches the reference (1.439-1.443 vs 1.443); mean is ~1 luma higher than run 13 (position differs). Detail flat.

## Findings first (evidence)

1. **The table edge band is now a pale striped placeholder, and it is visible from both seats.** The near edge face shows
   flat horizontal pinstripes with vertical seams across the bottom of the player's view (`main-gp` x 420-1500,
   y 1030-1080, seams near x 660 and 1260; `black-gp` same place). Close-ups: `topL` x 0-1920, y 710-870; `seatL`
   x 900-1920, y 870-1080; `seatR` x 0-1000, y 880-1080; `nails` x 180-1150, y 350-470 (through the finger gap);
   `neartable` y 760-1080 with seams near x 290, 960, 1620. **This is the edge band, not the floor:** in `topL` the
   hexagonal floor tiles appear below it (x 1450-1920, y 870-1080), and run 13's same `main-gp` strip was dark wood.
   `946f345` ("r14: stripes and seams with per-face UVScale") targets it but is not in this build.
2. **Hand tone patches fixed.** The jagged darker region and the thumb cell blotches are gone (`seatR` x 700-1100,
   y 480-1000; `seatL` x 960-1040, y 430-560); grime is now soft at the knuckles and joints (`topL` x 330-450, y 270-400;
   x 700-850, y 550-700). Unchanged: no visible scars, veins faint, the nail on the right finger in `nails` is still a
   salmon-pink rectangle (x 1270-1380, y 560-720).
3. **Gown chest panel fixed.** The hard-edged flat lighter region is replaced by dark folded sleeve cloth with readable
   folds (`gown` x 300-700, y 500-1000). The jacket still has little surface filth beyond the shoulder spray
   (x 430-560, y 430-600).
4. **Annotator gloves fixed, coat not.** Plain dark leather gloves with fine grain (`ann-close` x 700-1200, y 380-1080);
   the coat and tan oversleeve are still flat, untextured colour (`ann-close` x 250-700, y 400-1080).
5. **Penumbra speckle unchanged on the game path.** With SMRT 32/16 applying, the king's shadow edge is still grainy
   (`kingb` x 850-950, y 600-720), as are the shadows in `knight` (x 1000-1150, y 500-900).
6. **Unchanged:** board blood and smears, pieces, studs, clipboard (`clipboard` diff 0.8, still pristine), face, cuff
   weave stretch (`watch2` x 700-1300, y 0-900), the pale wedge under the watch lugs (`watch` x 110-280, y 650-740).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 13 | Run 14 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Unchanged (`opponent` diff 0.9) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same+ | Chest panel replaced by folded sleeve; little filth (finding 3) |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 6 | 6 | same+ | Patches gone, soft grime; no scars, faint veins, pink nail (finding 2) |
| Pieces | 8 | 8 | same | Unchanged |
| Board | 7 | 7 | same | Unchanged |
| Blood / wear | 7 | 7 | same | Unchanged |
| Table | 7 | **6** | -1 | Pale striped, seamed edge band in both seat views (finding 1) |
| Props / clutter | 7 | 7 | same | Unchanged; record pristine |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Penumbra speckle persists on the game path (finding 5) |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same | Same striped band at the bottom; otherwise unchanged |
| **Average** | **7.07** | **7.00** (105/15) | -0.07 | Lowest rows 6 (hands, table); two at 8 |

**V3 (every row >= 6 and average >= 7): met, exactly (7.00).** Any further regression breaks it. If `946f345` turns the
band back into plain dark wood in both seat views, table returns to 7 (7.07).

**V4 (hands >= 7): 6, not met.** The C16 fixes removed the last procedural tell (the jagged patches), but the reference's
hands are visibly veined, scarred and dirty; ours show soft grime and freckles, faint veins, no scars, and one pink nail.

**V5 (no placeholder/broken asset): not met.** Fixed since run 13: jagged hand tone patches, gown flat chest panel,
Annotator camouflage gloves, the band's segment seams and marble knots (replaced, see new). Still present: pink nail
rectangle (`nails` x 1270-1380, y 560-720), cuff weave stretch (`watch2` x 700-1300, y 0-900), pale wedge under the
watch lugs (`watch` x 110-280, y 650-740), speckled shadow penumbrae (`kingb` x 850-950, y 600-720; `knight`
x 1000-1150, y 500-900), Annotator flat coat and oversleeve (`ann-close` x 250-700, y 400-1080). New: pale striped,
seamed table edge band visible from both seats (`main-gp`/`black-gp` x 420-1500, y 1030-1080; finding 1). Checked, not
found: floating props, world-grid materials, hand/piece or finger/cage penetration, HUD overlap (22 views).

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Edge band (table 6 -> 7, protects V3).** Cause: `build_scene.py` C16 edge band (face + lip box, ~line 2710) with
   a per-face UVScale that samples the scan so narrowly it renders as stripes, plus per-face UV restarts (seams).
   Change: verify `946f345` in the next capture from both seats and `topL`; if stripes remain, use world-aligned
   (box-projected) UVs from the table material itself so the band matches the top's grain with no seams.
2. **Hands to 7 (V4).** Cause: `ue5/tools/textures/skin.py`: scars too faint to read, vein relief low after C15/C16
   calming, nail albedo of one finger outside the plate colour. Change: 2-3 scars with raised pink rims on the hand backs,
   vein normal +30 % on the hand back only, clamp nail albedo per finger, a little dried blood in one cuticle.
3. **Penumbra speckle (lighting).** Cause: not SMRT sample count (32/16 applies on the game path, no change): the lamp
   spot's source radius in `spot()` (~line 2219) blurred by VSM, then TSR. Change: smaller source radius plus contact
   shadows on the lamp spot, or `r.Shadow.Virtual.SMRT.ExtrapolateMaxSlopeLocal` lower; re-check `kingb` on the game path.
4. **Blood from the seat (blood/wear 7 -> 8).** Cause: `blood_decals()` board decals are small and on the far half;
   `blood.py` `smear()` combs bristle lines. Change: larger dark smears and drips on the near frame and the table edge
   between the hands; a solid smear body with a ragged tail.
5. **Annotator coat and oversleeve.** Cause: `MI_AnnotatorCoat` tint without visible weave. Change: garment.py jacket
   tile at higher normal strength, grime at cuffs and elbows.
6. **Cuff weave and watch wedge.** Cause: WearFlatAlbedo leaves the weave normal; the strap stub mesh. Change: fade the
   weave normal by WearMask.B; remove the stub.
7. **Record wear (props 7 -> 8).** Cause: `paper_material()` / `forms.py` print a clean form. Change: mug ring, smudges,
   a crease, moves pencilled in as the game proceeds.
8. **Jacket filth (clothing 7 -> 8).** Cause: `gown_material()` grime limited to the shoulder spray. Change: collar and
   cuff grime, sweat darkening at the chest, a dried drip line from the cage.

## Character design

Caged patient: silhouette, cage, pose, dark olive jacket (now with proper sleeve folds) and the darker face match the
reference from the seat; the gap is surface filth. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker
eye grid, coif, ledger, plain leather gloves); his coat and oversleeve remain the least finished materials.

# Earlier runs (summary)

- **Run 13 (2026-12-10, `ca17413`), average 7.07, V3 met for the first time.** Face and blood/wear to 7 (darker greyer
  face; red dried spatter, bleach-like splat gone); studs smoothed; record legible. Open then: jagged hand tone patches,
  pink nail, gown chest panel, edge band seams and marble knots, penumbra speckle, flat Annotator coat, blotched gloves.

- **Run 12 (2026-12-10, `c6ff22d`), average 6.93.** Clothing 7 (dark olive gown); hand procedural tells removed but hands
  cleaner (6); round blot and edge fur fixed. Open then: pale bleach-like frame splat, combed board smears, hard-edged hand
  tone patches, faceted brass studs, flat Annotator coat and blotched gloves; clipboard close-up misaimed.

- **Run 11 (2026-12-09, `c1f8f09`), average 6.87.** Pieces 8 (boxwood, neck patch gone, king blood), table/props/UI 7;
  V2 game path 11.93/11.57 (TSR 90 % + Sharpen 1.0). Open then: blood as brush strokes and a pale frame splat, round
  table blot, contour-ring knuckle dirt and stripe scar (hands 6), clean beige gown, edge fur fringe, flat Annotator coat.

- **Run 10 (2026-12-09, `796a069`), average 6.60.** No row moved; main/Black first scored from the game path (TSR 83 %,
  gp detail 10.28/9.83). White piece sine grain fixed; open then: knight neck patch, flat disc blood pool on the near
  edge, table decals invisible, clean gown, nail-less left index/middle (hands 6), clipboard smear, hand-thumbnail HUD card.

- **Run 9 (2026-12-08, `e5c4090`), average 6.60.** Every row >= 6 for the first time. Background fixed (legible
  WARD B, frosted window p95 52, no bar sparkle, cabinet slab gone); ebony black set; board wear reads. Open then:
  sine-wave grain on white pieces, blood too dark to read, clean table top, clean beige gown, hands unchanged (6),
  game-path frames unreadable (alpha ~0; fixed in `0ef84a7`).
- **Run 7 (2026-10-16, `b847d2d`), average 6.27.** Lamp became the key (mouth p95 215); window, WARD B, cabinet
  added; board pit grid gone. Open then: dashed bar sparkle, lightbox window (p95 135), saturated blood, drawn claw
  gouges and a red rectangle on the table, clean hot opponent, hands 6 (no index/middle nails). Blood/wear and table at 5.
- **Run 6 (2026-10-15, `da356aa`), average 6.00.** C2.3-C6 lighting/materials/board/hands; V5 list of 13 defects
  (gown dither, red edge decal, fur edge streaks, flat lamp mouth, double clipboard header, square dot grid, faceted
  knight and watch bezel, strap tab, HUD portrait smear).
- **Baseline (2026-10-13, `a82c55d`), average 5.53.** Independent judge pass that set the rows used since.
