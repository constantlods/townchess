# Visual judge report (stage 2)

Latest: **run 15 (2026-12-10, `b229169`)**: average **7.13** (run 14 7.00, +2 row-points); every row >= 7; **V3 met, V4 met (first time)**; V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13.

# Run 15 (2026-12-10): judge re-score after C16f/C17

Branch `chore/game-studios-framework`, build `b229169` (C17 merged; `6fa2fa4`, the watch steel change, is **not** in this
evidence). No build PC used. Evidence: `docs/graphics/judge/run15-*.jpg` (1920x1080; all coordinates below are in these),
same views as run 14. **Main and Black rows are scored from the game-path frames** (TSR 90 %); `main`/`main-gp` are a
different position from run 14. Mean luma difference vs run 14: neartable 6.6, seatL 3.9, watch 3.7, watch2 3.4,
hands 2.6 (changed); kingb 0.9, gown 0.9, clipboard 0.8, board 1.2, pieces 1.2, opponent 1.4, ann-close 1.8 (unchanged).

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.34 | 94.0 | 1.441 | 1.655 | **11.71** (run 14 11.68) |
| Main, full res | 28.51 | 95.0 | 1.442 | 1.658 | 11.97 (run 14 11.94) |
| Black, game path | 27.01 | 90.7 | 1.446 | 1.649 | **11.33** (run 14 11.40) |
| Black, full res | 27.07 | 91.2 | 1.449 | 1.650 | 11.60 (run 14 11.55) |

Tone and colour at the reference (r/g 1.441-1.449); detail flat at ~90 % on the game path.

## Findings first (evidence)

1. **Edge band fixed.** The pinstriped band (the engine world grid on a deleted material) is gone from both seats: the
   bottom of `main-gp`/`black-gp` (x 420-1500, y 1030-1080) now shows a lamp-lit oak lip over a plain dark face. Close-ups
   agree (`neartable` lip y 760-835 with fine grain, dark slab face below; `seatL` x 1000-1920, y 870-980; `topL`
   x 0-1920, y 710-870). No seams visible. The lit lip is a little bright and flat where the lamp hits it (`main-gp`
   x 510-750, y 1035-1060), acceptable.
2. **Hands reach the V4 bar in close-up.** Veins: the dorsal vein ridges are clearly stronger than run 14 (`seatL`
   x 250-900, y 330-650 side by side with run 14). Scars: three healed scars on the left hand (`seatL` x 580-620,
   y 370-410; `topL` x 720-790, y 710-780 and x 730-780, y 920-1050). Nails: plates are now grey-yellow with dark dirty
   free edges and no pink (`nails` x 900-1010, y 430-620 and x 1270-1380, y 550-720). Dirt: soft knuckle and joint grime
   (`topL` x 330-450, y 270-400; x 700-850, y 550-700). From the seat the left hand's veins read slightly better
   (`main-gp` x 150-550, y 840-1000). Flaws: the `topL` scars are smooth pale glossy worm-stripes with no rim or pitting;
   the thumbnails are flat bright cream plates with a hard edge (`seatR` x 575-650, y 780-910; `seatL` x 1295-1370,
   y 725-850), and the right thumbnail reads as a pale dot from the seat.
3. **Cuff weave reduced, not gone.** `watch2` no longer shows the grey-blue ribbed swirl; a milder stretched weave remains
   along the fold (x 800-1250, y 200-800). The pale wedge under the lugs is unchanged (`watch` x 110-280, y 650-740;
   its fix is not in this build).
4. **Annotator coat unchanged in evidence.** The herringbone/twill scans are not visible at either distance: the coat and
   oversleeve still read as flat colour (`ann-close` x 250-700, y 400-1080; diff 1.8).
5. **Unchanged:** face, jacket, board, blood, pieces, record; penumbra speckle on the game path (`kingb` x 850-950,
   y 600-720; `knight` x 1000-1150, y 500-900).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 14 | Run 15 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Unchanged |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | Unchanged |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 6 | **7** | +1 | Stronger veins, three scars, dirty grey-yellow nails, grime; worm-like scars, bright thumbnails (finding 2) |
| Pieces | 8 | 8 | same | Unchanged |
| Board | 7 | 7 | same | Unchanged |
| Blood / wear | 7 | 7 | same | Unchanged |
| Table | 6 | **7** | +1 | Striped band gone; oak lip and dark face in both seats (finding 1) |
| Props / clutter | 7 | 7 | same | Unchanged; record pristine |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Penumbra speckle persists |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same | Band fixed there too |
| **Average** | **7.00** | **7.13** (107/15) | +0.13 | Every row >= 7; two at 8 |

**V3 (every row >= 6 and average >= 7): met** (7.13; lowest row 7).

**V4 (hands >= 7: veins, dirt, nails in a close-up): met, 7.** All three now read in the close-ups (finding 2). It is a
7, not more: the scars are smooth stripes and the thumbnails flat bright plates.

**V5 (no placeholder/broken asset): not met.** Fixed since run 14: striped world-grid edge band, pink nail. Still
present: stretched cuff weave, reduced (`watch2` x 800-1250, y 200-800), pale wedge under the watch lugs (`watch`
x 110-280, y 650-740; fix `6fa2fa4` not in this build), speckled shadow penumbrae (`kingb` x 850-950, y 600-720;
`knight` x 1000-1150, y 500-900), Annotator flat coat and oversleeve (`ann-close` x 250-700, y 400-1080). New: flat
bright cream thumbnails (`seatR` x 575-650, y 780-910; `seatL` x 1295-1370, y 725-850), smooth pale worm-stripe scars
(`topL` x 720-790, y 710-780; x 730-780, y 920-1050). Checked, not found: floating props, world-grid materials, hand/piece
or finger/cage penetration, HUD overlap (22 views).

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Watch wedge (V5).** Cause: the polished case underside mirrored the lamp; `6fa2fa4` (worn, duller steel) is
   committed but not captured. Change: capture it; if the wedge remains, it is the strap stub mesh: remove or tuck it.
2. **Thumbnails and scars (hands 7 -> 8, V5).** Cause: `ue5/tools/textures/skin.py` nail plate albedo/roughness on the
   thumbs (no grime gradient, near-white) and the scar strokes (uniform width, glossy, no rim). Change: thumb plates
   darker grey-yellow with a lunula and grime toward the free edge, roughness 0.5; scars with tapered ends, a slightly
   raised pink-white rim, matte centre.
3. **Annotator coat (V5).** Cause: `MI_AnnotatorCoat` / oversleeve: the herringbone and twill scans are applied at a
   tiling or normal strength too low to read at seat or close-up distance. Change: tiling so one herringbone repeat is
   ~1 cm on the mesh, normal strength x2, grime at cuffs and elbows; re-check `ann-close`.
4. **Penumbra speckle (lighting, V5).** Cause: the lamp spot's source radius in `spot()` (~line 2219) with VSM, not the
   SMRT count. Change: smaller source radius plus contact shadows; re-check `kingb` on the game path.
5. **Cuff weave (V5).** Cause: the weave normal still stretches on the rolled fold after the mask fix. Change: fade the
   weave normal (not only albedo) by WearMask.B at the fold.
6. **Blood from the seat (blood/wear 7 -> 8).** Cause: `blood_decals()` small, far-half decals; `blood.py` `smear()`
   bristle lines. Change: larger dark smears and drips on the near frame and the table edge between the hands.
7. **Record wear (props 7 -> 8).** Cause: `paper_material()` / `forms.py` clean form. Change: mug ring, smudges, a crease,
   pencilled moves.
8. **Jacket filth (clothing 7 -> 8).** Cause: `gown_material()` grime limited to the shoulder spray. Change: collar and
   cuff grime, sweat darkening, a dried drip from the cage.

## Character design

Caged patient: silhouette, cage, pose, dark folded jacket and darker face match the reference from the seat; the gap is
surface filth. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker eye grid, coif, ledger, leather
gloves); his coat and oversleeve still read as flat colour in the evidence.

# Earlier runs (summary)

- **Run 14 (2026-12-10, `a9a5b6d`), average 7.00, V3 met exactly.** Hand tone patches, gown chest panel and Annotator
  gloves fixed; table dropped to 6 for a pale pinstriped edge band (the engine world grid) visible from both seats. Open
  then: pink nail, no visible scars, cuff weave, lug wedge, penumbra speckle, flat Annotator coat.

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
