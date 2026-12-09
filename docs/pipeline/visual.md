# Visual judge report (stage 2)

Latest: **run 10 (2026-12-09, `796a069`)**: average **6.60** (run 9 6.60, no row moved); every row >= 6; V3, V4, V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60.

# Run 10 (2026-12-09): judge re-score after C12

Branch `chore/game-studios-framework` at `796a069`. No captures, no build PC. Evidence: `docs/graphics/judge/run10-*.jpg`
(run 9's 19 cameras + `main-gp`/`black-gp`), full-res PNGs `tcmetrics/r10/`, compared with `r9/`. Coordinates are in
the 1920x1080 originals. **Main and Black rows are scored from the game-path frames** (what the player sees, TSR 83 %).
The alpha fix is verified: both `*_gp.png` now have alpha 255 throughout.

| Frame | Mean | p95 | r/g | g/b | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.04 | 96.7 | 1.488 | 1.675 | **10.28** |
| Main, full res | 27.74 | 95.7 | 1.488 | 1.676 | 10.61 (run 9 10.72) |
| Black, game path | 26.18 | 89.9 | 1.499 | 1.666 | **9.83** |
| Black, full res | 26.43 | 91.8 | 1.496 | 1.667 | 10.43 (run 9 10.44) |

**Game path vs full res.** Same tone and colour (means within 0.3, r/g identical); the 83 % TSR frame loses 15-25 %
of local edge energy (judge's Laplacian per box, full -> gp): left hand 5.3 -> 4.3, near-left table 6.8 -> 5.3,
board 12.4 -> 10.2, gown 8.5 -> 6.8. Visibly: hand veins and knuckle relief smear, the white pieces' edges soften,
shadow edges at the piece bases are stair-stepped in both (scratch crop of the left knight, main x 560-760, y 640-880).
No row changes score on it, but it is now the largest single V2 cost (-0.3 main, -0.6 Black). The game-path main
frame is a later position (a captured white pawn left of the board), so it is not pixel-comparable to `main`.

## Findings first (evidence)

1. **C12 barely changed the main view.** Full-res run 9 vs run 10 crops are near-identical; detail fell slightly
   (10.72 -> 10.61). Every C12 change is visible only in close-ups.
2. **White grain fixed.** The sine/zigzag pattern is gone (`run10-nails` vs `run9-nails`, `run10-rook`). What
   is left is smooth, clean cream with fine pits: it reads as painted plaster or clay, not boxwood. There are still no
   chips, no grime in the recesses, no blood on any white piece. The pale rectangle on the left knight's neck is still
   there (main x 625-645, y 765-780, both paths).
3. **Blood now reads as blood up close, not from the seat.** The board splats are oxblood red-brown (`run10-rook`
   x 380-700, y 60-200: a correct result). From the seat (`run10-main-gp`) no board mark reads as red; the reference has
   dark red visible on the squares, the frame and the near table. The new near-edge pool is a **uniform flat round
   disc** with a hard edge and no thickness, run or soak (`run10-table` x 540-700, y 260-360; `run10-hands` x 700-800,
   y 580-620): it reads as a sticker.
4. **Open-table decals do not register.** Near-left region detail is 7.0 (run 9) -> 6.8 (run 10 full) -> 5.3 (gp); the
   new Scratch decals read only as faint arcs left of the hand (main x 0-300, y 950-1080). The near-edge face still has
   fuzzy fur streaks (`run10-table` y 380-700), plus a pale bleached Scuff patch (x 700-1000, y 200-330).
5. **Gown darker, still clean.** Gown box mean 25 -> 22, p95 73 -> 69; still one even, unstained beige canvas from the
   seat (main x 700-1150, y 300-560). Face and scalp unchanged (`run10-opponent` = `run9-opponent`); the specular change
   (0.72) is not visible.
6. **Hands: small close-up gain, nothing from the seat.** The leopard blotches on the fingers are softer and fewer
   (`run10-nails` x 450-1000, y 0-450 vs run 9); the right thumbnail has a cuticle line (`run10-seatR` x 380-470,
   y 500-610). Unchanged: left index/middle tips are smooth caps with no nail (`run10-seatL` x 820-940, y 250-400),
   worm-like vein ridges, one orange tone, no scars. In `main-gp` TSR smears what relief there is.

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 9 | Run 10 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 6 | 6 | same | Clean damp skin, scalp still hot (finding 5) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 6 | 6 | same+ | Darker but still clean, no stains (finding 5) |
| Mask | 7 | 7 | same | Hammered iron basket; no rust |
| Player hands | 6 | 6 | same+ | Softer dirt, thumb cuticle; index/middle nail-less, smeared by TSR (finding 6) |
| Pieces | 7 | 7 | same+ | Sine grain gone; white now clean clay-like, knight neck patch (finding 2) |
| Board | 7 | 7 | same | Stains, rubs, oxblood splats up close; clean frame, softened by TSR |
| Blood / wear | 6 | 6 | same+ | Oxblood correct up close, unreadable from the seat; disc pool (finding 3) |
| Table | 6 | 6 | same | New decals do not register; fur edge, bleached scuff (finding 4) |
| Props / clutter | 6 | 6 | same | Clipboard record lines still smear (main x 1430-1830, y 580-780) |
| Environment | 8 | 8 | same | WARD B, frosted barred window, beds, desk |
| Lighting | 7 | 7 | same | Lamp key right; uniform orange cast, hot board pool and scalp |
| Camera / composition | 7 | 7 | same | Unchanged; wrists cut by the bottom edge |
| UI / HUD | 6 | 6 | same | Player card is still a hand thumbnail (main x 35-100, y 28-90) |
| Black-seat view (gp) | 7 | 7 | same | Ebony foreground pieces, legible sign; gp detail 9.83 (full 10.43) |
| **Average** | **6.60** | **6.60** (99/15) | 0 | No row below 6; one at 8 |

**V3 (every row >= 6 and average >= 7): not met.** Rows met (lowest 6); average 6.60, needs +6 row-points. The seven
6s are unchanged: face, clothing, hands, blood/wear, table, props, UI.

**V4 (hands >= 7): 6, not met.** Close-up dirt improved; no nail on the left index/middle, veins worm-like, single
albedo tone, no scars; from the seat (game path) the hands read as smooth orange.

**V5 (no placeholder/broken asset): not met.** Fixed since run 9: white piece sine grain. Still present: knight neck
patch, faceted knight close up, gown shoulder stipple (mild), near-edge fur streaks, cuff weave stretch and strap
tab (`run10-watch`, `run10-watch2`), clipboard smear. New: the flat disc blood pool on the near edge. Checked, not
found: floating props, world-grid materials, hand/piece or finger/cage penetration (21 views).

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Blood that reads from the seat (blood/wear 6, board 7).** Cause: `build_scene.py` `blood_decals()`: board splats
   are small and Dried 0.65 sits below the board's own albedo under the lamp; the near-edge pool is one round decal
   with a uniform mask. Change: 3-4 larger irregular smears and drips across 2-3 light squares and the board's near
   frame (main x 700-1300, y 700-900), DriedColor ~0.12/0.02/0.015 with roughness 0.35 where thick; replace the
   pool disc by an `ue5/tools/textures/blood.py` mask with a ragged edge, darker rim, a run over the edge face.
2. **Game-path sharpness (V2 -0.3/-0.6, hands, pieces).** Cause: `TCGame.cpp` quality setup (line ~125:
   `Pct = Level == 3 ? 83`) plus `r.Tonemapper.Sharpen=0.5` in `DefaultEngine.ini`. Change: Sharpen 0.5 -> 1.0, and
   try 90 % at Epic (per the cost notes there, ~1 ms) or `r.TSR.History.ScreenPercentage 200`; re-measure gp detail.
3. **Near-table wear that registers (table 6, V2 near-left).** Cause: `blood_decals()` Scratch/Scuff decals: low
   opacity/NormalAmount, and the near-edge face's stretched UVs (table mesh in `ue5/tools/blender/props.py`). Change:
   Scratch NormalAmount x2 and albedo contrast up so cuts catch the lamp; drop the bleached Scuff; box-project a CC0
   wood scan (ambientCG/Poly Haven) on the edge face to kill the fur.
4. **Hands to 7 (V4).** Cause: `ue5/tools/textures/skin.py` nail mask misses the left index/middle tips; vein ridges
   come from the normal map's thin noise strokes. Change: place the nail plate from the hand UV for all ten fingers
   (albedo lighter, roughness 0.35, cuticle line), widen and soften the vein normal (fewer, longer, branching), 10-15 %
   albedo variation (redder knuckles), 1-2 healed scars on the left back.
5. **White pieces: use, not plaster (pieces 7).** Cause: piece instance ~line 2480 (`GrimeThreshold 0.58`, grime
   barely shows; no albedo variation once grain is 0). Change: a CC0 boxwood/maple albedo triplanar at low strength,
   grime driven by `piece_ao.py` cavity into the recesses, a chip decal and one blood smear on a near white piece;
   fix the knight neck patch in its texture/UV.
6. **Gown stains (clothing 6).** Cause: `gown_material()` (line ~2286) is a tint; `ue5/tools/textures/garment.py`
   grime too weak at seat distance. Change: 3-4 large irregular sweat/dirt stains and a dried blood spray on chest and
   cuffs at 3x strength, darker collar/armpits.
7. **Opponent face and scalp (face 6).** Cause: face/scalp skin section in `build_scene.py` and `Lamp_Opponent` aim.
   Change: grime and stubble shadow on the face, scalp roughness up / grime in creases, aim the lamp 5-10 deg lower.
8. **Clipboard smear and HUD card (props 6, UI 6).** Cause: `paper_material()` (no anisotropic filtering / sharpen
   mips); `ATCHUD::Portrait()` in `TCGame.cpp` with `ue5/tools/win/portraits.ps1`. Change: TextureGroup with 16x aniso,
   Sharpen mips, thicker rules; a desaturated patient-number mugshot card for the player.

## Character design

Caged patient: silhouette, cage and pose match the reference and read in the lamp light. Materials remain the gap: the
reference's figure wears a filthy dark stained jacket and has a dirty face; ours has a darker but clean beige gown and
clean damp skin. The Annotator is not in this run's evidence; not judged.

# Earlier runs (summary)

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
