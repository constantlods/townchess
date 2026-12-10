# Visual judge report (stage 2)

Latest: **run 12 (2026-12-10, `c6ff22d`)**: average **6.93** (run 11 6.87, +1 row-point); every row >= 6; V3, V4, V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93.

# Run 12 (2026-12-10): judge re-score after C14

Branch `chore/game-studios-framework` at `c6ff22d` (C14 merged). No build PC used. Evidence: `docs/graphics/judge/run12-*.jpg`
(1920x1080; all coordinates below are in these), the run 11 views plus `clipboard`. **Main and Black rows are scored
from the game-path frames** (TSR 90 %). `main`/`main-gp` are a different game position from run 11 (not pixel-comparable);
the close-ups are the same cameras, so per-view mean luma differences vs run 11 were measured (pieces, knight, kingb,
board, neartable, watch2, hands: <= 1.8, i.e. unchanged; gown 4.8, opponent 4.3, ann-close 8.5, topL 3.8).
**Evidence gap:** `run12-clipboard.jpg` is misaimed: it shows only the open table top left of the board with the bowl rim
(x 400-800, y 0-100) and no clipboard; the clipboard is judged from `main`/`main-gp` again.

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.22 | 93.6 | 1.459 | 1.657 | **11.84** (run 11 11.93) |
| Main, full res | 28.10 | 93.4 | 1.460 | 1.659 | 12.03 (run 11 12.14) |
| Black, game path | 26.78 | 89.9 | 1.466 | 1.650 | **11.47** (run 11 11.57) |
| Black, full res | 26.69 | 89.6 | 1.467 | 1.654 | 11.67 (run 11 11.79) |

Tone moved toward the reference (main gp mean 28.80 -> 28.22, r/g 1.474 -> 1.459): mostly the darker gown and face.
Detail -0.1 on every frame: the darker opponent and the calmer hands carry less contrast (and the position differs).
Game path vs full res unchanged (gap 0.19/0.20).

## Findings first (evidence)

1. **Gown now dark olive drab from the seat (the main C14 win).** The beige gown is gone; from both seats it reads as a
   dark soiled jacket close to the reference's (`main-gp` x 700-1150, y 290-560; `black-gp` same). The shoulder blood
   spray is still there but darker (x 730-800, y 340-420). Up close the hard-edged flat lighter panel on the chest remains
   (`gown` x 400-700, y 520-880) and the surface has no weave or fold grime.
2. **Face/scalp: marginally darker, same read.** Face mean -2.6 luma (`opponent`), scalp a little less orange
   (`main-gp` x 830-1010, y 40-110), but the scalp is still a smooth, clean orange dome under the lamp; the face behind
   the cage is unchanged in detail (`opponent` x 560-1300, y 280-700).
3. **Player hands: procedural tells removed, and the dirt with them.** Gone: the contour-ring knuckle dirt (`topL`
   x 1060-1280, y 200-430 now one soft blotch), the stripe scar, the lumpy melted ridge (`seatL` x 300-600, y 380-620 now
   smooth tendons), the thumb dirt (`seatR` x 600-900, y 790-930). What is left is a cleaner, smoother hand than run 11:
   freckles, faint relief, no visible scars, no grime from the seat. New: hard-edged lighter tone patches (`seatR`
   x 900-1060, y 480-560; a sharper tone seam at the wrist, `seatL` x 200-300, y 470-700). The pink nail rectangle is
   unchanged (`nails` x 1270-1380, y 560-720).
4. **Blood: the round blot is gone, nothing redder.** The right Pool became a barely visible smear (`main-gp`
   x 1700-1900, y 790-860, compare run 11's dark disc). The board, its smears and splat are pixel-identical to run 11
   (`board` diff 1.4: brush-stroke smears x 350-540, y 300-390 and x 1210-1450, y 680-800; pink-tan splat x 380-640,
   y 580-770), so Dried 0.85 / matte made no visible change. The pale beige near-frame splat is unchanged (`neartable`
   x 490-650, y 380-460). From the seat only the white king's foot reads as blood (`main-gp` x 985-1060, y 815-850).
5. **Near table edge: fur fringe fixed.** The lip now carries a continuous band (`neartable` x 0-1920, y 760-830); the
   bristles are gone, but the band's grain is a horizontally smeared streak (stretched UV look). Table top wear as run 11.
6. **Watch/cuff unchanged.** `watch2` diff 1.0: the cuff fold weave still swims (x 700-1300, y 0-900); the pale wedge
   under the lugs is still there (`watch` x 110-280, y 650-740).
7. **Annotator: gloves and calmer plate, coat still flat.** Brown leather gloves per CHARACTERS.md, but their albedo is a
   blotchy camouflage/reptile pattern (`ann-close` x 700-950, y 580-1000). The repeated round pock stamps are gone (plate
   now dents and scratches, x 560-1350, y 0-700). The coat is darker slate but still an untextured flat colour; the tan
   oversleeve is a flat lumpy patch (`ann-close` x 330-650, y 670-1000).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 11 | Run 12 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 6 | 6 | same+ | Slightly darker; scalp still a clean orange dome (finding 2) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 6 | **7** | +1 | Dark olive soiled jacket from both seats; chest panel up close (finding 1) |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 6 | 6 | same | Rings/stripe/ridge gone but cleaner than run 11; tone patches (finding 3) |
| Pieces | 8 | 8 | same | Unchanged (`pieces`, `knight`, `kingb` diff <= 1.7) |
| Board | 7 | 7 | same | Unchanged; brush-stroke smears, faceted brass pins (`kingb` x 215-380, y 990-1080) |
| Blood / wear | 6 | 6 | same | Disc blot gone; board blood unchanged, pale frame splat, less red from the seat (finding 4) |
| Table | 7 | 7 | same+ | Fur fringe gone; smeared band grain (finding 5) |
| Props / clutter | 7 | 7 | same | Record unchanged in `main-gp` (x 1400-1900, y 590-770); close-up misaimed |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Unchanged; speckled penumbrae at piece bases (`kingb` x 600-900, y 550-800) |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same+ | Darker gown helps; detail 11.47 |
| **Average** | **6.87** | **6.93** (104/15) | +0.07 | No row below 6; two at 8 |

**V3 (every row >= 6 and average >= 7): not met.** Rows met (lowest 6); average 6.93, needs +1 row-point. The three
6s: face, hands, blood/wear.

**V4 (hands >= 7): 6, not met.** C14 removed the procedural tells but did not add what the reference shows: no grime in
creases from the seat, no visible scars, veins faint; the hands now read cleaner than in run 11.

**V5 (no placeholder/broken asset): not met.** Fixed since run 11: round Pool blot, near-edge fur fringe, contour-ring
knuckle dirt, stripe scar, lumpy hand ridge, Annotator repeated pock stamps, Annotator bare hands. Still present: pale
beige near-frame splat (`neartable` x 490-650, y 380-460), pink nail rectangle (`nails` x 1270-1380, y 560-720), cuff
weave stretch (`watch2` x 700-1300, y 0-900), pale wedge under the watch lugs (`watch` x 110-280, y 650-740), gown flat
chest panel (`gown` x 400-700, y 520-880), faceted brass board pins, speckled shadow penumbrae, Annotator flat coat and
oversleeve (`ann-close` x 250-700, y 400-1080). New: hard-edged tone patches on the player's hands (`seatR` x 900-1060,
y 480-560; `seatL` x 200-300, y 470-700), camouflage-blotch glove albedo (`ann-close` x 700-950, y 580-1000), smeared
grain on the new edge band (`neartable` y 760-830). Checked, not found: floating props, world-grid materials, hand/piece
or finger/cage penetration, HUD overlap (22 views). Capture defect (not the game): `clipboard` misaimed.

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Blood that reads as blood (blood/wear 6 -> 7, V3).** Cause: `build_scene.py` `blood_decal_material()` still replaces
   albedo with a DriedColor that is lighter than the dark frame and close to the light squares (board unchanged at Dried
   0.85); `blood.py` `smear()` combs parallel bristle lines. Change: Multiply (darken-only) blend with a minimum
   darkening of ~50 %, a solid smear body with a ragged tail, and 2-3 seat-scale drips over the near frame and table
   edge (`drips()`), then re-check `board`/`neartable`.
2. **Hands to 7 (V4).** Cause: `ue5/tools/textures/skin.py` C14 grime film is uniform (~line 639) and the scars are too
   faint; the "seat-scale tone variation" mask (~line 245) thresholds into hard-edged patches. Change: grime driven by
   crease/cavity (knuckle folds, nail edges, cuticles) at 30-40 % darkening, 2 scars with raised pink rims, smoothstep the
   tone mask over 1-2 cm; fix the pink nail (clamp nail albedo to the plate colour).
3. **Opponent face/scalp (face 6, V3).** Cause: `patient_face_bc()` (~line 2476) grime too weak on the scalp; the lamp
   still hits a smooth dome. Change: scalp roughness 0.6+, grime and blotchy sun damage on the crown, stubble shadow; or
   aim `Lamp_Opponent` a further 5 deg down.
4. **Gown chest panel and fold grime (clothing 7 -> 8).** Cause: a UV island of the gown with its own tint/normal in
   `gown_material()` (~line 2417). Change: match the island's tint and normal intensity, add fold-line grime from the
   garment normal (cavity) so the dark cloth keeps its form.
5. **Annotator glove and coat.** Cause: skin.py `gloves` variant albedo noise (camouflage blotches); `MI_AnnotatorCoat`
   still a tint without a texture. Change: leather gloves from a CC0 leather scan (Poly Haven `brown_leather` at
   tiling 8, as `MI_Gloves` ~line 2642 already uses) with wear on the knuckles; the garment.py jacket tile on the coat.
6. **Cuff weave and watch wedge.** Cause: `WearFlatAlbedo` (ed6c22a) did not change `watch2` visibly; the weave normal
   still stretches on the rolled cuff; the wedge is the strap stub mesh in `watch.py`/props. Change: fade the weave
   normal with WearMask.B too; delete or tuck the stub under the band.
7. **Piece-base shadows (lighting).** Cause: shadow filtering noise on the lamp `spot()` (~line 2219). Change: contact
   shadows on the lamp or higher shadow filter quality; re-check `knight`/`kingb`.
8. **Capture rig.** Cause: the `clipboard` camera in the capture script aims at the open table. Change: re-aim at the
   record (main x 1400-1900, y 590-770) so props can be judged up close.

## Character design

Caged patient: silhouette, cage and pose match the reference; the dark olive jacket now matches its read from the seat;
the clean orange scalp remains the gap. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker eye grid,
coif, ledger, now gloved) and reads as a different character; his coat and gloves are the least finished materials in
the scene.

# Earlier runs (summary)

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

