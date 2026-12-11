# Visual judge report (stage 2)

Latest: **run 18 (2026-12-11, `788ee92`, v0.9.0)**: average **7.13** (no row moved); every row >= 7; **V3, V4 and V5 met** (no placeholder or broken asset found in 21 views).
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13, run 16 7.13, run 17 7.13, run 18 7.13.

# Run 18 (2026-12-11): judge re-score after C20

Branch `chore/game-studios-framework`, build `788ee92` (C20: VSM local-light texel dither 0.3, ResolutionLodBiasLocal
-1.5; version 0.9.0). No build PC used. Evidence: `docs/graphics/judge/run18-*.jpg` (1920x1080; all coordinates below
are in these), 21 views (same set as run 17). **Main and Black rows are scored from the
game-path frames** (TSR 90 %); `main`/`main-gp` are a different position from run 17 (`black-gp` shows the CHECK banner).
Mean luma difference vs run 17: 0.5-1.4 in every close-up except `opponent` 2.4 (a small framing shift, same content).
`run18-metrics.json` carries no commit field; it is dated 2026-12-11.

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.42 | 94.8 | 1.440 | 1.654 | **11.90** (run 17 11.93) |
| Main, full res | 28.36 | 94.8 | 1.440 | 1.655 | 12.08 (run 17 12.14) |
| Black, game path | 26.98 | 90.9 | 1.448 | 1.646 | **11.52** (run 17 11.61) |
| Black, full res | 26.99 | 91.3 | 1.446 | 1.648 | 11.76 (run 17 11.87) |

Metrics flat (detail -0.03/-0.09, within position noise); tone and colour at the reference.

## Findings first (evidence)

1. **Stair-steps on the king's base gone.** Run 17's torn-paper shadow edges across both base bands are now smooth,
   soft edges (`kingb` x 900-1000, y 350-650, side by side with run 17).
2. **Penumbra speckle has not come back.** Piece-shadow edges keep the thin fine-grain fringe of run 17, not the coarse
   dither of runs 10-16 (`knight` x 1000-1150, y 500-900; `kingb` x 850-950, y 600-720; `pieces` x 340-460,
   y 190-290); from both seats the shadows read clean.
3. **Annotator rivet-strip shadow: geometry, not aliasing (run 17 correction).** Its saw-tooth edge (`ann-close`
   x 990-1030, y 20-420) is unchanged by the finer shadow pages, and its teeth repeat at the spacing of the strip's
   shingled plates (the horizontal plate bands at x 930-990): it is the true shadow of the overlapping plate ends. Run 17
   listed it as a V5 defect; it is withdrawn.
4. **Strict pass, nothing found:** `main`, `main-gp`, `black`, `black-gp`, `ann-main`, `ann-close`, `board`, `pieces`,
   `knight`, `kingb`, `neartable`, `clipboard`, `gown`, `opponent`, `hands`, `nails`, `seatL`, `seatR`, `topL`, `watch`,
   `watch2`. Checked for: floating props, world-grid or missing materials, stretched UVs or swimming weave, hard-edged
   mask patches, penetration (hand/piece, finger/cage), shadow speckle or stair-steps, HUD overlap (the red CHECK banner
   over "Your move" in `black-gp` x 905-1015, y 985-1050 is laid out cleanly).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 17 | Run 18 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Unchanged |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | Unchanged |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 7 | 7 | same | Unchanged |
| Pieces | 8 | 8 | same | Unchanged; clean shadow edges |
| Board | 7 | 7 | same | Unchanged |
| Blood / wear | 7 | 7 | same | Unchanged |
| Table | 7 | 7 | same | Unchanged |
| Props / clutter | 7 | 7 | same | Unchanged |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same+ | Stair-steps gone, speckle not back (findings 1, 2) |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | CHECK banner clean |
| Black-seat view (gp) | 7 | 7 | same | Unchanged |
| **Average** | **7.13** | **7.13** (107/15) | 0 | Every row >= 7; two at 8 |

**V3 (every row >= 6 and average >= 7): met** (7.13).

**V4 (hands >= 7: veins, dirt, nails in a close-up): met, 7.**

**V5 (no placeholder/broken asset in any view): met.** Fixed since run 17: stair-stepped shadow edges on the king's base.
Withdrawn: the Annotator rivet-strip saw-tooth (geometry, finding 3). No remaining placeholder or broken-asset defect found
in the 21 views.

## Top 8 fixes (payoff per effort, towards 8s; cause in code; free assets or code only)

1. **Blood from the seat (blood/wear 7 -> 8).** `blood_decals()`: larger dark smears and drips on the near frame and the
   table edge between the hands; solid smear bodies in `blood.py` `smear()` (no combed bristle lines,
   `board` x 350-540, y 300-390).
2. **Jacket filth (clothing 7 -> 8).** `gown_material()`: collar and cuff grime, sweat darkening, a dried drip from the cage.
3. **Record wear (props 7 -> 8).** `paper_material()` / `forms.py`: mug ring, smudges, a crease, pencilled moves.
4. **Face (7 -> 8).** `patient_face_bc()`: crown grime and stubble shadow; the crown is still a smooth warm dome up close.
5. **Mask (7 -> 8).** Cage material: rust in joints and on the brow band, a little dried blood on the nose bar.
6. **Hands (7 -> 8).** `skin.py`: deeper crease grime, one bloodied cuticle, softer thumbnail rim.
7. **Board (7 -> 8).** Board frame wear and a blood run over its near edge (shared with fix 1).
8. **UI (7 -> 8).** Grit on the HUD panels and a stained patient card, to match the reference's worn UI.

## Character design

Caged patient: silhouette, cage, pose, dark folded jacket and darker face match the reference from the seat; the gap is
surface filth. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker eye grid, coif, ledger, leather
gloves, folded dark coat, soiled tan oversleeve) with no material defect.

# Earlier runs (summary)

- **Run 17 (2026-12-10, `8553f27`), average 7.13, V3 and V4 met; V5 1 defect.** Penumbra speckle, bright thumbnails,
  cuff weave, watch wedge and Annotator moire fixed; dither 0 left stair-stepped shadow edges up close (king's base; the
  rivet-strip item was later withdrawn as geometry).

- **Run 16 (2026-12-10, `193ec01`), average 7.13, V3 and V4 met.** Scars fixed (matte, ragged); most C18 changes not
  visible. V5 then: bright thumbnails, stretched cuff fold, watch wedge, penumbra speckle, Annotator oversleeve moire.

- **Run 15 (2026-12-10, `b229169`), average 7.13, V3 and V4 met (V4 for the first time).** Hands 7 (stronger veins,
  scars, dirty grey-yellow nails) and table 7 (world-grid band fixed). Open then: worm-stripe scars, bright thumbnails,
  cuff weave, lug wedge, penumbra speckle, flat Annotator coat.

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
