# Visual judge report (stage 2)

Latest: **run 20 (2026-12-18, build `d372522`)**: average **7.20** (no row moved); V3, V4 met; **V5 not met: the red rectangle is still there** (the wrong decal was dropped). Top view now readable.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13, run 16 7.13, run 17 7.13, run 18 7.13, run 19 7.20, run 20 7.20.

# Run 20 (2026-12-18): judge re-score after the v0.9.1 run-19 fixes

Build `d372522` (metrics file commit `d372522`). Evidence: `docs/graphics/judge/run20-*.jpg` (1920x1080), the run 19 views.
Mean luma difference vs run 19: `top` 19.3 and `top-b` 18.9 (re-aimed), every other view 0.5-3.6 (seat views are a new
position). Metrics flat: main game path detail 12.30 (run 19 12.24), mean 28.48, r/g 1.438.

## Findings

1. **The red rectangle is still on the near table.** `neartable` x 540-670, y 620-720 and `main-gp` x 765-850,
   y 970-1000 are pixel-identical to run 19 (side by side). Cause: `d372522` removed the board-level frame smear
   `("Smear", -26.4, 6, 12, 3.0, 4, "board")` but kept `("Smear", -31.0, -6, 13, 4.0, 178, "edge")` in `build_scene.py`
   `blood_decals()` placements (~line 3272), and that edge smear on the table strip in front of the frame is the
   rectangle the evidence shows (4 cm tall, so only the smear texture's dense head survives). Change: drop or replace that
   entry (a Spatter, or a larger smear whose tail shows).
2. **Top view fixed for piece identity.** With the 25 deg tilt the pieces show in profile: crowns, mitres, crosses and
   rook crenellations read for both colours, including the far dark pieces (`top` x 720-1200, y 280-410; `top-b` near
   dark pieces x 680-1240, y 580-790). The lamp shade still sits in the top-left corner (x 330-620, y 0-180) but no
   longer under the player card; the opponent's hands and jacket at the top edge (x 740-1140, y 0-230) are fine. No
   defect found in either frame.
3. **Strict V5 pass** over all 23 views: apart from finding 1, no placeholder or broken asset (no cage/face contact, no
   floating props, missing or world-grid materials, stretched UVs, shadow speckle or stair-steps, HUD overlap).

## Scores

No row changed (average 7.20, 108/15; every row >= 7; pieces, props, environment at 8). Blood/wear stays 7 with the
rectangle noted.

**V3: met** (7.20). **V4: met** (hands 7). **V5: not met, 1 defect:** hard-edged red rectangular smear on the near table
between the hands (`neartable` x 540-670, y 620-720; faint from the seat, `main-gp` x 765-850, y 970-1000).

**Top view: pass** (playable, every piece identifiable in both colours).

# Earlier runs (summary)

- **Run 19 (2026-12-11, `0405a5f`, v0.9.1 candidate), average 7.20, V3/V4 met, V5 1 defect.** Props 8 (worn, living game
  record); cage mask now clear of the face (oversized round cage); new top view playable but black K/Q/B hard to tell
  apart from straight above; a red rectangle smear on the near table.

- **Run 18 (2026-12-11, `788ee92`, v0.9.0), average 7.13, V3, V4 and V5 met (V5 for the first time).** Stair-stepped
  shadow edges gone, speckle not back; the Annotator rivet-strip saw-tooth withdrawn as geometry.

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
