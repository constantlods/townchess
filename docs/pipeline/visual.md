# Visual judge report (stage 2)

Latest: **run 11 (2026-12-09, `c1f8f09`)**: average **6.87** (run 10 6.60, +4 row-points); every row >= 6; V3, V4, V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87.

# Run 11 (2026-12-09): judge re-score after C13

Branch `chore/game-studios-framework` at `c1f8f09` (C13 merged). No build PC used. Evidence: `docs/graphics/judge/run11-*.jpg`
(1920x1080; all coordinates below are in these), 22 views incl. the Annotator (`ann-main`, `ann-close`); no clipboard
close-up, so the clipboard is judged from `main`/`main-gp`. **Main and Black rows are scored from the game-path frames**
(TSR at 90 %). Metrics: `run11-metrics.json`, same metric as run 10 (luma at 1045 px vs the reference crop).

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.80 | 94.3 | 1.474 | 1.660 | **11.93** (run 10 10.28) |
| Main, full res | 28.69 | 93.9 | 1.475 | 1.664 | 12.14 (run 10 10.61) |
| Black, game path | 27.43 | 90.8 | 1.481 | 1.655 | **11.57** (run 10 9.83) |
| Black, full res | 27.35 | 90.8 | 1.479 | 1.654 | 11.79 (run 10 10.43) |

**Game path vs full res.** The gap shrank from 0.33/0.60 to 0.21/0.22 (90 % + Sharpen 1.0); detail is now 92 % of
the reference on the game path (V2 cost -1.0 main, -1.4 Black, was -2.7/-3.1). Part of the gain is real new surface
detail (table wear, piece grain), part is sharpening. Colour moved toward the reference (r/g 1.488 -> 1.474) but the
frame is still ~2 luma brighter and a little more orange than the reference. No visible sharpen halos on hands or piece
edges (gp vs full crop, main x 150-700, y 820-1080).

## Findings first (evidence)

1. **Table wear now registers from the seat.** Pale scraped mottling on the open top left and right of the board
   (`main-gp` x 0-400 and 1500-1920, y 820-950; `black-gp` x 0-480, y 600-830). It reads more as flaking/lichen than
   scraped wood, but the even oiled brown is gone. The near edge face still has a bristly fur fringe along its lower
   lip (`neartable` x 0-1920, y 740-820).
2. **Pieces read as wood.** Boxwood figure, cavity grime, small chips (`knight` x 380-1000, y 0-800; `pieces`); the
   knight neck patch is gone (`knight`, `main-gp` x 600-700, y 690-780). The white king's foot carries a dried smear
   visible from the seat (`main-gp` x 985-1060, y 815-850), but up close it is a soft airbrushed tint, no edge, no run
   (`kingb` x 1050-1550, y 420-750).
3. **Blood: still not the reference.** Board smears are brighter but read as dragged brush strokes with parallel
   bristle lines (`board` x 350-540, y 300-390; x 1210-1450, y 680-800); the large board splat is pink-tan, not oxblood
   (`board` x 380-640, y 580-770). The near-frame Spatter is now **pale beige, like bleach** (`neartable` x 490-650,
   y 370-460). The right-hand table Pool is a rounded uniform blot (`main-gp` x 1780-1900, y 780-850). From the seat
   only the king foot and the right blot read as red.
4. **Hands: nails fixed in close-up, nothing new from the seat.** Real nail plates with dirt under the free edge
   (`nails` x 900-1010, y 440-620), thumb nails (`seatR` x 575-660, y 770-920), freckles, a scar (`seatL` x 520-600,
   y 380-420). New procedural tells: knuckle dirt drawn as **concentric contour rings** (`topL` x 1060-1280, y 200-430;
   x 830-1000, y 90-240), a wrist scar that is a straight pale stripe (`topL` x 720-760, y 930-1080), one nail a hard
   pink rectangle (`nails` x 1270-1380, y 560-720), a lumpy melted ridge on the left back (`seatL` x 300-600, y 380-620).
   From the seat the hands remain smooth orange with a few ridges (`main-gp` x 150-700, y 830-1080).
5. **Gown: stains up close, one spray from the seat.** Blood spray on the left shoulder reads from the seat
   (`main-gp` x 730-800, y 340-420; `gown` x 430-560, y 430-600); the rest of the gown is still clean beige with a
   hard-edged flat lighter panel on the chest (`gown` x 400-700, y 520-880, `main-gp` x 700-800, y 330-500). Face has
   some cheek grime (`opponent` x 1100-1250, y 430-560); the scalp is still hot and clean (`opponent` x 560-880, y 0-180).
6. **HUD and clipboard.** The player card is now a masked-patient mugshot with a number placard, a bordered card and a
   voice trace; actions sit on icon plates (`main-gp` x 30-320, y 20-95; x 25-220, y 455-585). The record faces the
   seat with a WARD B header, legible ruled rows and a pencil (`main-gp` x 1400-1900, y 590-770); the handwriting is
   still an unreadable blur and a hard dark streak crosses the sheet (x 1470-1590, y 655-680).
7. **The Annotator (first judged).** Silhouette matches CHARACTERS.md: two-leaf riveted plate, checker eye grid,
   coif, ledger (`ann-main` x 800-1030, y 0-300; book x 420-740, y 450-540). Materials are the weakest in the scene:
   the slate coat is a flat untextured olive with no weave, seams or grime (`ann-close` x 250-700, y 400-1080;
   `ann-main` x 720-1150, y 280-560); the plate carries repeated identical round pock stamps (`ann-close`
   x 600-1350, y 0-600); hands are bare and clean (the spec says gloved).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 10 | Run 11 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 6 | 6 | same+ | Cheek grime; scalp still hot and clean (finding 5) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 6 | 6 | same+ | Shoulder spray reads; rest clean, flat chest panel (finding 5) |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 6 | 6 | same+ | Nails and nail dirt up close; contour-ring dirt, stripe scar; smooth from the seat (finding 4) |
| Pieces | 7 | **8** | +1 | Boxwood figure, cavity grime, chips, king blood; neck patch gone (finding 2) |
| Board | 7 | 7 | same | Stains and smears read; brush-stroke smears, pink splat, faceted brass pins (`pieces` x 575-660, y 855-920) |
| Blood / wear | 6 | 6 | same+ | Brighter, but brush strokes, pale near-frame splat, round blot (finding 3) |
| Table | 6 | **7** | +1 | Wear overlays register from both seats; edge fur fringe remains (finding 1) |
| Props / clutter | 6 | **7** | +1 | Record faces the seat, ruled rows, header, pencil; script still blurred (finding 6) |
| Environment | 8 | 8 | same | WARD B, frosted barred window, beds, desk, wheelchair |
| Lighting | 7 | 7 | same | Lamp key right; scalp hot; speckled shadow penumbrae at piece bases (`knight` x 1000-1150, y 500-900) |
| Camera / composition | 7 | 7 | same | Unchanged; wrists cut by the bottom edge |
| UI / HUD | 6 | **7** | +1 | Mugshot card with trace, icon action plates (finding 6) |
| Black-seat view (gp) | 7 | 7 | same+ | Sharper (gp detail 11.57), table wear visible; same issues as main |
| **Average** | **6.60** | **6.87** (103/15) | +0.27 | No row below 6; pieces and environment at 8 |

**V3 (every row >= 6 and average >= 7): not met.** Rows met (lowest 6); average 6.87, needs +2 row-points. The four
6s: face, clothing, hands, blood/wear.

**V4 (hands >= 7): 6, not met.** Nails, nail dirt and scars now exist in close-up (the run 10 blocker), but the dirt
is drawn as contour rings, the scar as a stripe, the vein ridges lumpy, and from the seat the hands read smooth orange.

**V5 (no placeholder/broken asset): not met.** Fixed since run 10: knight neck patch, faceted knight, near-edge disc
pool, gown shoulder stipple, watch strap slab (strap now wraps the wrist, `watch2` x 1350-1920, y 560-1080), clipboard
smear (now ruled and legible in layout). Still present: near-edge fur fringe (`neartable` y 740-820), cuff weave stretch
(`watch2` x 700-1300, y 0-900), a pale wedge under the watch lugs (`watch` x 110-280, y 650-740), round uniform Pool
blot (right table). New: pale beige near-frame splat, contour-ring knuckle dirt and stripe scar, hard pink nail
rectangle, gown flat chest panel, faceted brass board pins (`kingb` x 215-380, y 990-1080), speckled shadow penumbrae,
Annotator flat coat and repeated pock stamps. Checked, not found: floating props, world-grid materials, hand/piece or
finger/cage penetration, HUD overlap (22 views).

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Blood that reads as blood (blood/wear 6 -> 7, V3).** Cause: `build_scene.py` `blood_decal_material()`/`blood_decals()`
   (Dried 0.65 lerps toward a light DriedColor on light squares; the near-frame `("Spatter", -26.5, -8, ...)` lands pale
   on the dark frame) and `ue5/tools/textures/blood.py` `smear()` (parallel bristle streaks). Change: blend Multiply
   (darken) instead of replacing albedo, so blood is always darker than what it lands on; smear mask with a solid
   body and ragged tail, not combed lines; replace the right `Pool` by a `drips()` run over the table edge.
2. **Hands to 7 (V4).** Cause: `ue5/tools/textures/skin.py` ~line 385, `abs(sin(pos.z * 9))` "knuckle wrinkles" gives
   the contour rings; the scar is one straight stroke in `variant()`; vein heights too steep. Change: replace the sine
   by an fbm-warped crease mask across each knuckle only, scars as tapered curved strokes with a pink rim, soften
   vein normal strength ~40 %, fix the one pink nail (nail albedo clamp), more grime in creases so it reads from the seat.
3. **Gown and face (clothing 6, face 6).** Cause: `gown_material()` (~line 2417) with `garment.py` garment_c13c: stains
   are local; the chest panel is a UV island with a different tint/normal. Change: 3-4 large dark sweat/grime washes
   across chest and belly at seat scale, darken the whole gown 20 %, match the chest island's tint; face/scalp:
   `patient_face_bc()` grime on the scalp, roughness up so the lamp highlight breaks up.
4. **Near-edge fur fringe (table, V5).** Cause: `("Wear", -31.5, 0, 60, 6.5, 0, "edge")` and the edge Scratch/Scuff
   decals (depth 1.05 at top+0.45) still graze the lower lip, plus stretched UVs on the edge face in
   `ue5/tools/blender/props.py`. Change: edge decal depth 0.6, and box-map a CC0 wood scan on the edge face.
5. **Annotator materials.** Cause: `MI_AnnotatorCoat` (~line 3598) is a tint over `BaseColor: None`. Change: use the
   garment.py jacket tile (weave, seams, grime) with the slate tint; vary the plate's pock stamps (rotate/scale per
   instance or bake them) and add gloves per CHARACTERS.md.
6. **Piece-base shadows (lighting).** Cause: speckled penumbra = shadow-map filtering noise on the lamp spot (`spot()`
   ~line 2219, source radius) left unresolved by TSR. Change: raise `r.Shadow.FilterMethod`/PCSS samples or enable
   contact shadows on the lamp, then re-check `knight`.
7. **Board brass pins and king blood.** Cause: `MI_BoardBrass` on low-poly pin heads (board mesh in `props.py`); king
   smear is a soft mesh-local blob (~line 433). Change: 16-24 segment pin heads with bevel; king smear with a hard
   upper edge and 2 drips, darker core.
8. **Record handwriting and table wear look.** Cause: `paper_material()` (~line 733) mip blur; `stains.py` `wear()`
   blotch shape (lichen-like). Change: 16x aniso + sharpen mips, thicker pen strokes; wear mask elongated along the
   grain with fine parallel scrapes.

## Character design

Caged patient: silhouette, cage and pose match the reference and read in the lamp light; materials remain the gap
(clean beige gown with one spray vs the reference's filthy dark jacket; clean hot scalp). The Annotator matches the
CHARACTERS.md silhouette (two-leaf riveted plate, checker eye grid, coif, ledger) and reads clearly as a different
character, but his coat is a flat placeholder-grade tint, the plate's wear is stamped, and his hands are bare.

# Earlier runs (summary)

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
