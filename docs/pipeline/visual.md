# Visual judge report (stage 2)

Latest: **run 19 (2026-12-11, `0405a5f`, v0.9.1 candidate)**: average **7.20** (run 18 7.13; props 7 -> 8); every row >= 7; V3, V4 met; **V5 not met: 1 new defect** (a red rectangle smear on the near table). Mask clear of the face; new top view playable with one readability caveat.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13, run 16 7.13, run 17 7.13, run 18 7.13, run 19 7.20.

# Run 19 (2026-12-11): judge re-score after C21 (v0.9.1 candidate)

Build `0405a5f`. No build PC used. Evidence: `docs/graphics/judge/run19-*.jpg` (1920x1080; all coordinates below are in
these), the run 18 views plus `top` and `top-b` (the new over-the-board view, White and Black). **Main and Black rows are
scored from the game-path frames** (TSR 90 %); `main`/`main-gp` are a different position from run 18. Mean luma difference
vs run 18: opponent 9.7, gown 7.9, black 5.1, clipboard 4.7, main 3.9, ann-close 3.5 (changed); board 1.4, pieces 1.1,
kingb 0.8, watch2 0.5 (unchanged).

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.46 | 95.3 | 1.436 | 1.639 | **12.24** (run 18 11.90) |
| Main, full res | 28.28 | 95.3 | 1.436 | 1.641 | 12.55 (run 18 12.08) |
| Black, game path | 27.12 | 91.9 | 1.440 | 1.632 | **11.92** (run 18 11.52) |
| Black, full res | 26.91 | 91.0 | 1.439 | 1.635 | 12.11 (run 18 11.76) |

Detail up 0.3-0.5 (HUD grit, worn record, more grime); g/b moved toward the reference (1.654 -> 1.639).

## Findings first (evidence)

1. **Mask clearance: fixed.** The cage now stands off the face all round: in `opponent` the bars sit well in front of
   brow, cheeks and nose with visible air between (side bars x 320-500 vs cheek x 520-560; nose bar x 880-1040 in front of
   the nose), in `gown` the chin ring sits below the jaw (x 660-1250, y 430-500), and from both seats the face reads
   behind the cage, not through it (`main-gp` x 790-1045, y 30-330; `black` same). Trade-off: at 1.15 the cage is a
   large round "fishbowl" that encloses the whole crown; the reference's cage fits closer. Rust on the band is subtle.
2. **Record worn and alive (props 7 -> 8).** `clipboard`: coffee ring with a second offset ring (x 1410-1760,
   y 530-870), a diagonal fold crease (x 380-1480, y 180-660), tally marks (x 530-640, y 900-1080), a circled "?" and a
   pencil note "...not let him win" (x 1400-1900, y 900-1080); in `top` the rows carry the actual moves and the opening
   name (x 1390-1620, y 320-470). From the seat the ring reads (`main-gp` x 1700-1830, y 690-730).
3. **New V5 defect: a red rectangle on the near table.** The new near-frame smear lands on the open table between the
   hands as a hard-edged red-brown block with straight sides (`neartable` x 540-670, y 620-720), faintly visible from the
   seat (`main-gp` x 765-850, y 970-1000). The same failure as run 7's red rectangle.
4. **Board blood unchanged.** `board` is identical to run 18 (diff 1.4): the "solid body" smears do not show there; the
   combed bristle smears remain (x 350-540, y 300-390; x 1210-1450, y 680-800).
5. **Hands:** heavier crease and knuckle grime (`topL` x 330-450, y 180-400; x 700-850, y 520-720), a bloodied cuticle
   (`nails` x 1180-1300, y 500-600); thumb rim softer. Same score: it was already 7.
6. **HUD grit:** white dust specks and a scratch on the cards (`main-gp` x 30-320, y 20-95); legible, reads as worn
   glass, and the new "Board View (V)" plate matches the others (x 25-245, y 593-630).
7. **Unchanged:** jacket (darker but no new filth visible), Annotator, pieces, watch, shadows (no speckle, no stair-steps).

### Top view (`top`, `top-b`; not a scored row)

Playable. The whole board is visible, every square and every piece can be located, the long lamp shadows do not hide
any piece, and the record beside it is legible. Caveats: (a) the far side's dark pieces seen from straight above reduce
to dark round tops on dark squares, so the **black king, queen and bishops are hard to tell apart** (`top` x 830-1250,
y 250-310; `top-b` near side x 900-1030, y 780-850), as are the white king and queen in `top-b` from above; knights and
rooks read by silhouette; (b) the lamp shade fills the top-left corner (x 0-450, y 0-330) under the player card and clock;
(c) no defect (no clipping, missing materials or penetration) found in either frame.

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 18 | Run 19 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Face reads behind the cage; crown inside the cage now |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | No new filth visible |
| Mask | 7 | 7 | same+ | Clear of the face; oversized round cage (finding 1) |
| Player hands | 7 | 7 | same+ | Crease grime, bloodied cuticle (finding 5) |
| Pieces | 8 | 8 | same | Unchanged |
| Board | 7 | 7 | same | Unchanged (finding 4) |
| Blood / wear | 7 | 7 | same- | New red rectangle on the near table (finding 3) |
| Table | 7 | 7 | same | Unchanged |
| Props / clutter | 7 | **8** | +1 | Worn, living game record (finding 2) |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Clean shadows |
| Camera / composition | 7 | 7 | same | Seat views unchanged; top view noted separately |
| UI / HUD | 7 | 7 | same+ | Grit, Board View plate (finding 6) |
| Black-seat view (gp) | 7 | 7 | same | Detail 11.92 |
| **Average** | **7.13** | **7.20** (108/15) | +0.07 | Every row >= 7; three at 8 |

**V3 (every row >= 6 and average >= 7): met** (7.20). **V4 (hands >= 7): met, 7.**

**V5 (no placeholder/broken asset): not met: 1 defect.** Strict pass over all 23 views (incl. `top`, `top-b`):
1. Hard-edged red rectangular smear on the near table between the hands (`neartable` x 540-670, y 620-720; faint from the
   seat, `main-gp` x 765-850, y 970-1000).
Checked, not found: cage/face penetration (fixed), floating props, world-grid or missing materials, stretched UVs, hard
mask patches, shadow speckle or stair-steps, HUD overlap.

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Red rectangle (V5).** Cause: the new C21 near-frame "Smear" decal in `build_scene.py` `blood_decals()` placements is
   small enough that only the smear texture's dense square head survives the radial fade (the C10b cause of run 7's
   rectangle). Change: make it a Spatter/drip, or enlarge it so the tail shows, and keep its footprint on the frame.
2. **Top view piece identity.** Cause: camera straight down (or nearly). Change: tilt it ~20-25 deg toward the player so
   crowns, mitres and crosses show in profile; optionally a subtle rim light so black tops separate from dark squares.
3. **Board smears (blood/wear 7 -> 8).** The C21 solid-body smears are not on the board in the evidence; check the board
   decals were rebuilt (`blood.py` `smear()` output and the board placements).
4. **Cage fit (mask 7 -> 8).** 1.15 scale clears the face but reads oversized; try ~1.08 with the forward offset, plus
   visible rust in joints.
5. **Jacket filth (clothing 7 -> 8).** `gown_material()`: collar and cuff grime and sweat darkening strong enough to read
   at seat distance.
6. **Top view lamp intrusion.** Move the top camera or hide the lamp shade in that view so the corner under the HUD card is
   clear.
7. **Face (7 -> 8).** Crown grime and stubble now sit inside the cage; add cheek grime readable from the seat.
8. **Hands (7 -> 8).** Seat-scale grime contrast; one visible scar on the back of the right hand.

## Character design

Caged patient: silhouette, pose, dark jacket and darker face match the reference from the seat; the cage no longer
touches the face but is larger than the reference's close-fitting cage. The Annotator matches CHARACTERS.md with no
material defect.

# Earlier runs (summary)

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
