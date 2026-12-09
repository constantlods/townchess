# Visual judge report (stage 2)

Latest: **run 9 (2026-12-08, `e5c4090`)**: average **6.60** (run 7 6.27); every row now >= 6; V3, V4 and V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 (2026-10-15) 6.00, run 7 (2026-10-16) 6.27, run 9 6.60.

# Run 9 (2026-12-08): judge re-score after C10 (m, b, r) and C11

Branch `chore/game-studios-framework` at `e5c4090` (feature/photorealistic-renderer + the studio framework, the merged
C10 round and C11). No captures taken by the judge and no build PC use; the lead's evidence was judged:
`docs/graphics/judge/run9-*.jpg` (same 19 cameras as run 7) and the full-resolution PNGs in `tcmetrics/r9/`.
Reference: `reference-northstar.png` main panel (0..1045 x 0..685). Coordinates are in the 1920x1080 originals.
Scored from the **full-resolution** seat frames (the game-path frames were reported as black; see tooling note).

V1/V2 (`tcmetrics/metrics.py`, reproduces the reference at 26.62 / 97.1 / 1.443 / 1.619 / 12.94):

| Frame | Mean | p95 | r/g | g/b | Detail (V2) |
|---|---|---|---|---|---|
| Main, full res | 27.90 | 95.7 | 1.486 | 1.678 | 10.72 (run 7 11.48) |
| Black, full res | 26.47 | 90.2 | 1.496 | 1.677 | 10.44 (run 7 11.08) |
| Main, game path (RGB, alpha dropped by the judge) | 27.99 | 96.0 | 1.486 | 1.677 | 10.42 |
| Black, game path (RGB, alpha dropped by the judge) | 26.11 | 88.3 | 1.496 | 1.674 | 9.94 |

Region luma, main (judge's boxes, run 7 jpg in brackets): lamp mouth p95 215 (210), scalp p95 97 (97; target <= 90,
not met), window p95 **52 (131)**, board mean 57 (58; target 40-50, still hot), left hand mean 33 (34), WARD B p95 120 (94).

**Tooling note (new, verified).** `tcmetrics/r9/r9_main_gp.png` and `r9_black_gp.png` are not black: their RGB is
a normal frame (R/G/B means 38.7 / 26.0 / 15.5) but the **alpha channel is ~0** (mean 0.95 of 255; the full-res
frames have alpha 255). Any alpha-aware viewer, and `metrics.py` (LANCZOS resize of RGBA premultiplies), show black
(metrics.py on the raw file: mean 0.15). Cause: `ue5/TownChess/Scripts/capture.py` `begin()`/`export()` with
`-TCGamePath=1` (main-view family + TSR writes scene-colour alpha into the RTF_RGBA8 target). Fix: `convert('RGB')`
in `metrics.py`, and flatten alpha in `export()` (or use RTF_RGB10A2 / a post-process that writes alpha 1). With
alpha dropped the game path costs 0.3-0.5 of detail, as in run 7; no row scores differently on it. Note the game-path
main frame is a later position (a captured white rook beside the board), so it is not pixel-comparable.

## On V2 (the detail drop 11.48 -> 10.72)

I agree the metric was inflated by defects. Laplacian on a 3x3 grid of the 1045 px frame (reference / run 7b / run 9):
top-centre 11.0 / 14.8 / **10.0** - run 7 was *above* the reference there, the dashed bar sparkle; removing it brings
the top band in line with the reference. The pieces' contour lines added fake edges in the centre band too.
Where real detail is still missing: the **centre band** (board, pieces, opponent hands) 24.3 / 14.8 / 15.0 and the
**near table left** 15.8 / 7.9 / 7.7; bottom-centre 13.3 / 10.3 / 11.0. In the reference those are dense small
high-contrast marks: crusted blood, chipped varnish, deep scratches, dark pieces with crisp speculars, grime on
the board frame. Ours are smooth, evenly lit wood and clean white pieces. V2 should be won there, not by sharpening.

## Findings first (evidence)

1. **The background now matches the reference's story beats.** WARD B and its arrow are fully legible on the back
   wall (main x 1180-1340, y 40-220; partition bars end left of it); the window is a dim frosted grey-blue pane with
   square bars (p95 131 -> 52) and the dashed bar sparkle is gone (main x 560-940, y 0-300). The pale cabinet slab
   right of the clipboard is gone (desk forms; `run9-clipboard`, `run9-opphands`).
2. **The black set finally reads as ebony,** not bronze: near-black with a satin highlight (`run9-black` x 380-1750,
   y 450-900). From the Black seat this is close to the reference's dark pieces.
3. **White pieces gained a visible procedural pattern.** Close up, the turned grain is a regular zigzag/sine wave
   running round the body (`run9-rook` x 850-1050, y 150-700; `run9-rookseat`; `run9-nails` x 0-500). At 0.2 it is
   faint from the seat but reads as a CG pattern, not wood. Still no chips, dirt or blood on any white piece; the pale
   rectangle on the left knight's neck is still there (main x 625-645, y 765-780).
4. **Board wear works.** Stains, rubbed squares, scratches and droplets read from the seat (`run9-hands`, `run9-rook`
   squares); no pit grid. It is the closest element to the reference after the camera.
5. **Blood swung from too loud to almost invisible.** The saturated red is gone everywhere (`run9-rook` vs
   `run7-rook` x 600-1200, y 120-300), but the dried blood is now so dark it reads as dirt. The reference shows dark
   *red* blood clearly on the board, the frame and the near table; in the run 9 main view no mark reads as blood
   except the clipboard splat.
6. **Table: defects gone, wear missing.** The claw strokes and the red rectangle are gone (`run9-table` vs
   `run7-table-edge`). What is left is a clean brown top with faint dark nicks and a pale bleached Scuff patch on the
   near strip (`run9-table` x 500-1300, y 380-520). The near-edge face still shows fuzzy fur streaks (y 450-840).
7. **Opponent unchanged where it matters.** Gown grime on the upper chest does not read from the seat: still a pale
   clean beige garment (main x 700-1150, y 300-560) with a stipple in the shoulder shadow (x 1000-1150, y 380-560);
   the face is still clean, the scalp still the second-brightest surface.
8. **Hands unchanged** (`run9-seatL`, `run9-seatR`, `run9-nails` are the same as run 7).

## Scores (0-10 vs the reference; full-resolution frames)

| Element | Run 7 | Run 9 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 6 | 6 | same | Wet sheen, clean skin, scalp p95 ~97 (`run9-oppside`, `run9-opponent`) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage (main x 840-1000, y 240-480) |
| Opponent: clothing | 6 | 6 | same | C10m chest grime not visible from the seat; pale clean beige, shoulder stipple (finding 7) |
| Mask | 7 | 7 | same | Hammered iron basket, brow band (`run9-opponent`); no rust |
| Player hands | 6 | 6 | same | Unchanged: lumpy veins, blotchy dirt up close, index/middle tips without nails |
| Pieces | 6 | 7 | better | Ebonised black set reads right from both seats; white set: sine-wave grain close up, no chips/blood, knight neck patch |
| Board | 7 | 7 | same+ | Stains, rubbed finish, scratches, droplets read; still a clean frame and evenly lit (board mean 57) |
| Blood / wear | 5 | 6 | better | No more saturated red; board wear good; blood now too dark to read as blood (finding 5) |
| Table | 5 | 6 | better | Claw strokes and red rectangle gone; top too clean, fuzzy near-edge face, near-left detail 7.7 vs 15.8 |
| Props / clutter | 6 | 6 | same | Cabinet slab gone; clipboard record lines still smear into streaks (main x 1430-1830, y 580-780) |
| Environment | 7 | 8 | better | Legible WARD B + arrow, frosted barred window, beds, desk; the reference's depth cues all read |
| Lighting | 7 | 7 | same+ | Window accent now right (p95 52), no bar sparkle; scalp still hot, board pool hot, uniform orange cast |
| Camera / composition | 7 | 7 | same | Unchanged; wrists cut by the bottom edge |
| UI / HUD | 6 | 6 | same | Unchanged; the player card thumbnail is a hand with a watch, not a portrait (main x 35-100, y 28-90) |
| Black-seat view | 6 | 7 | better | Ebony pieces in the foreground, board wear, legible sign (`run9-black`); detail 10.44 |
| **Average** | **6.27** | **6.60** (15 rows) | +0.33 | No row below 6; one row at 8 |

**V3 (every row >= 6, average >= 7): not met.** Rows: met for the first time (lowest 6). Average 6.60 (99/15), 0.4 short:
seven rows sit at 6 (face, clothing, hands, blood/wear, table, props, UI); +6 row-points are needed (e.g. six of them to 7).

**V4 (hands >= 7: veins, dirt, nails): 6/10, not met.** No hand change since run 7. Veins read but are worm-like
(`run9-seatL` x 300-1000, y 250-600); dirt is a leopard-blotch pattern up close (`run9-nails` x 780-1400, y 0-500) and
barely reads in the main view; the right thumbnail reads, the left index/middle tips are smooth caps with no nail
(`run9-seatL` x 1230-1410, y 180-600); one uniform orange albedo, no scars.

**V5 (no placeholder, broken or clipping asset): not met.**

| Run 7 defect | Run 9 |
|---|---|
| Gown shoulder stipple | still present, mild (main x 1000-1150, y 380-560) |
| Dark grain in the white rook crown | superseded: all white pieces now carry a regular sine-wave grain close up (`run9-rook`) |
| Red rectangle on the table | **fixed** (`run9-table`) |
| Fur-like streaks on the near-edge face | still present (`run9-table` y 450-840) |
| Gridded bright panel behind the lamp | partly: it is the lit window/wall grid, now dim (p95 52), no longer reads as a panel |
| Pale rectangle on the left knight's neck | still present (main x 625-645, y 765-780) |
| Drawn claw-stroke gouges | **fixed** (now faint dark nicks; too faint, see table) |
| Faceted knight | still faceted close up (`run9-nails` x 0-900) |
| Cuff weave stretch, blocky strap tab | still present (`run9-watch`, `run9-watch2`) |
| HUD player portrait | not a smear, but a hand thumbnail instead of a face card |
| Dashed bar sparkle | **fixed** (C10r) |
| Flat bright lightbox window | **fixed** (frosted, p95 52) |
| Saturated blood | **fixed** (now the opposite problem: unreadable) |
| Clipboard record lines smear | still present (main x 1430-1830, y 580-780) |
| Right cabinet top slab | **fixed** |

New: the white pieces' periodic grain (finding 3). Checked and not found: no floating props, no world-grid
materials, no hand/piece or finger/cage penetration in the 19 views.

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Near-table wear and readable blood (table 6, blood 6, V2 near-left 7.7 vs 15.8).** Cause: `build_scene.py`
   `blood_decals()` places few Scratch/Scuff decals in the seat-visible strip, and `BLOOD_DRIED` (`Dried 1.0`) takes
   the blood to near-black. Change: 8-12 more Scratch and Scuff decals (rotated, 2-3 sizes) left of the board and on
   the near strip (main x 0-500 and 1300-1920, y 700-1000), Scratch NormalAmount up so the cuts catch the lamp; Dried
   0.6-0.7 so it stays oxblood (albedo ~0.08, 0.02, 0.015), plus 2-3 pools/runs at the board's near frame.
2. **White pieces: kill the sine grain, add use marks (pieces 7, V2 centre band).** Cause: the grain block in
   `build_master_material()` (rings from `frac(dist x GrainFreq + 0.35 sin + 0.12 sin)` sharpened by `^6`: a periodic
   line). Change: GrainAmount 0 on white and use a real CC0 boxwood/maple albedo (Poly Haven or ambientCG wood) via
   triplanar in the piece instances; add a cavity/AO-driven grime term and 2-3 chip decals plus one blood smear on a
   white piece near the player. Fix the knight neck patch in the knight's texture/UV in the same pass.
3. **Hands to 7 (V4).** Cause: `player_skins()` / `hand_decal_materials()` (noise-blotch dirt), and the hand mesh's
   index/middle fingertips (no nail geometry or mask). Change: nail mask from the MetaHuman hand UV (nail plate
   albedo + roughness 0.35 + a dark cuticle line), dirt driven by the cavity map into creases and under nails instead
   of value noise, 10-15 % albedo variation (redder knuckles, paler palms edge).
4. **Opponent gown and scalp (clothing 6, face 6).** Cause: `gown_material()` and `ue5/tools/textures/garment.py`
   (C10m chest grime too weak to read under the opponent lamp), face/scalp skin section (~line 2296) and
   `Lamp_Opponent` aim. Change: darken the gown base albedo ~25 %, big irregular stains and a dried blood spray on the
   chest/cuffs at 3x the current strength; scalp grime + roughness up to bring scalp p95 under 90.
5. **Clipboard record smear (props 6).** Cause: `paper_material(form_tex)` samples the form texture at a grazing
   angle without anisotropic filtering/sharpened mips. Change: TextureGroup UI/World with anisotropic 16x, mip gen
   Sharpen, 2x texture resolution; or thicker printed rules on the form.
6. **Board frame and square-edge detail (board 7, V2 centre band 15 vs 24).** Cause: `ue5/tools/textures/board.py`
   (wear only on the playing squares) and `board_squares_material()`. Change: chipped square edges, worn-through
   lacquer on the frame's near lip, darker grime in the frame's corners and around the brass pins; lower board mean
   57 -> <= 50 with a darker dark-square tint rather than less light.
7. **V5 holdovers: gown stipple, near-edge fur, cuff weave and strap tab.** Cause: gown normal NormalFade in
   `build_master_material()` (~line 345); the table edge face's stretched UVs (table mesh in `ue5/tools/blender/props.py`);
   the sleeve/watch props. Change: NormalFade further out on the gown, a box-projected wood scan on the edge face,
   a re-UV'd cuff roll and a bevelled strap keeper.
8. **HUD player card (UI 6).** Cause: `ATCHUD::Portrait()` in `TCGame.cpp` with `ue5/tools/win/portraits.ps1`
   (the player's "portrait" is a hand crop). Change: a patient-number badge/mugshot card for the player in the
   reference's style (dark frame, desaturated), the same treatment as the opponent's face card.

Tooling (not scored, do first): flatten alpha in `capture.py` `export()` and `convert('RGB')` in `metrics.py`, so the
game path is measured again (see the tooling note).

## Character design

Caged patient vs the reference and CHARACTERS.md: silhouette and pose match (bald head in a wire cage, steepled
hands, hunched shoulders) and read in the lamp light; the frosted window and WARD B now frame the head as in the
reference. Materials remain the gap: the reference's figure is a filthy dark stained jacket with a dirty face; ours is
a clean pale beige gown, clean damp skin and a hot scalp. The Annotator was not in this run's evidence; not judged.

# Earlier runs (summary)

- **Run 7 (2026-10-16, `b847d2d`), average 6.27.** Lamp became the key (mouth p95 215); window, WARD B, cabinet
  added; board pit grid gone. Open then: dashed bar sparkle, lightbox window (p95 135), saturated blood, drawn claw
  gouges and a red rectangle on the table, clean hot opponent, hands 6 (no index/middle nails). Blood/wear and table at 5.
- **Run 6 (2026-10-15, `da356aa`), average 6.00.** C2.3-C6 lighting/materials/board/hands; V5 list of 13 defects
  (gown dither, red edge decal, fur edge streaks, flat lamp mouth, double clipboard header, square dot grid, faceted
  knight and watch bezel, strap tab, HUD portrait smear).
- **Baseline (2026-10-13, `a82c55d`), average 5.53.** Independent judge pass that set the rows used since.
