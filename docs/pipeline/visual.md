# Visual judge report (stage 2)

Latest: **run 13 (2026-12-10, `ca17413`)**: average **7.07** (run 12 6.93, +2 row-points); every row >= 6; **V3 met** (first time); V4, V5 not met.
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07.

# Run 13 (2026-12-10): judge re-score after C14b/C15

Branch `chore/game-studios-framework` at `ca17413` (C15 merged). No build PC used. Evidence: `docs/graphics/judge/run13-*.jpg`
(1920x1080; all coordinates below are in these), the run 12 views with `clipboard` re-aimed. **Main and Black rows are
scored from the game-path frames** (TSR 90 %). `main`/`main-gp` are again a different game position (not
pixel-comparable); close-up cameras are the same, mean luma difference vs run 12: watch 1.2, watch2 0.6, ann-close 1.3,
ann-main 1.6 (unchanged); board 2.8, pieces 2.7, opponent 3.0, topL/seatL 3.2 (changed).

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 27.74 | 93.2 | 1.452 | 1.656 | **11.67** (run 12 11.84) |
| Main, full res | 27.79 | 93.4 | 1.453 | 1.659 | 11.95 (run 12 12.03) |
| Black, game path | 26.48 | 89.2 | 1.460 | 1.653 | **11.41** (run 12 11.47) |
| Black, full res | 26.37 | 89.2 | 1.459 | 1.652 | 11.66 (run 12 11.67) |

Tone is now the closest yet (main gp mean 27.74, r/g 1.452 vs ref 26.62/1.443). Detail slipped again (-0.17 main gp):
the darker opponent and softer hand masks carry less contrast; still 90 % of the reference on the game path.

## Findings first (evidence)

1. **Board blood now reads as dried blood up close; the bleach is gone.** The spatters are dark red with no pale film
   (`board` x 60-280, y 450-540; x 360-700, y 580-800, previously the pink-tan disc; x 1360-1460, y 320-400; new spatter
   x 1760-1920, y 760-880). The near-frame splat that read as bleach is now a dark, barely visible mark (`neartable`
   x 490-650, y 380-460). The two smears are still combed brush strokes (`board` x 350-540, y 300-390; x 1210-1450,
   y 680-800). From the seat a few more red marks read on the far-left squares (`main-gp` x 590-625, y 660-685;
   x 730-770, y 625-640) plus the white king's foot (x 985-1060, y 815-850); still far less than the reference.
2. **Opponent face darker and greyer.** Scalp and face dimmer from the seat (`main-gp` x 830-1010, y 40-330 vs run 12),
   deeper sockets and cheek shading up close (`opponent` x 560-1300, y 280-700). The crown is still a smooth warm dome up
   close (`opponent` x 560-880, y 0-180), but no longer the hottest thing in the frame.
3. **Brass studs smooth.** Round, no facets (`pieces` x 575-660, y 855-920; `kingb` x 215-380, y 990-1080).
4. **Record legible up close.** The re-aimed `clipboard` shows a clean printed form: WARD B / GAME RECORD header,
   WHITE PATIENT_65, BLACK (novice), ruled two-column move rows, a pencil with eraser (x 1330-1770, y 0-400). It is
   pristine: no stains, creases, rings or handwriting in the rows at this moment, which is out of place on this table.
5. **Hands: more grime, worse patch edges.** Soft knuckle and joint grime now reads (`topL` x 330-450, y 270-400;
   x 700-850, y 550-700), the wrist seam is gone (`seatL` x 200-300, y 470-700; `main-gp` right wrist x 1700-1800,
   y 960-1010). But the tone patch on the right hand is now a large jagged-edged darker region (`seatR` x 900-1060,
   y 490-640) with hard cell blotches along the thumb (x 700-1100, y 880-1000), and the same jagged edge on the left
   (`seatL` x 960-1040, y 430-560). The pink nail rectangle is unchanged (`nails` x 1270-1380, y 560-720).
6. **Table edge band: new seams and a marble look.** The eight segments each restart the texture: hard vertical seams
   (`neartable` x ~120 and ~960, y 760-1080) and dark branching knot lines on the slab face that read as marble, not
   wood (`neartable` x 0-1920, y 830-1080).
7. **Unchanged:** gown chest panel still a hard-edged flat lighter region (`gown` x 380-700, y 540-880; fold normals not
   visible); speckled shadow penumbrae still at piece bases (`knight` x 1000-1150, y 500-900; `kingb` x 850-950,
   y 600-720) despite SMRT 32/16; Annotator coat flat and gloves camouflage-blotched (`ann-close` x 250-700, y 400-1080;
   x 700-950, y 580-1000); cuff weave and lug wedge (`watch2`, `watch`).

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 12 | Run 13 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 6 | **7** | +1 | Darker, greyer, sockets/hollows; scalp no longer hot from the seat (finding 2) |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | Dark olive jacket; chest panel unchanged (finding 7) |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 6 | 6 | same | Grime reads, wrist seam fixed; jagged tone patches, pink nail (finding 5) |
| Pieces | 8 | 8 | same | Unchanged |
| Board | 7 | 7 | same+ | Studs smooth, blood reads red; combed smears (findings 1, 3) |
| Blood / wear | 6 | **7** | +1 | Red dried spatter, bleach and disc gone; seat read still light (finding 1) |
| Table | 7 | 7 | same | Band seams and marble knots replace the smeared band (finding 6) |
| Props / clutter | 7 | 7 | same+ | Record legible up close but pristine (finding 4) |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Penumbra speckle unchanged |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same+ | Darker opponent; detail 11.41 |
| **Average** | **6.93** | **7.07** (106/15) | +0.13 | No row below 6; two at 8 |

**V3 (every row >= 6 and average >= 7): met, by 1 row-point.** Lowest row: hands 6. A single regression undoes it.

**V4 (hands >= 7): 6, not met.** Seat-readable grime is back and the wrist seam is fixed, but the jagged tone patches
are now the most visible flaw in the close-ups, scars are not visible, veins faint, and the pink nail remains.

**V5 (no placeholder/broken asset): not met.** Fixed since run 12: pale near-frame splat, faceted brass studs, wrist tone
seam, smeared edge band grain. Still present: pink nail rectangle (`nails` x 1270-1380, y 560-720), hard-edged tone
patches on the hands, now larger (`seatR` x 900-1060, y 490-640 and x 700-1100, y 880-1000; `seatL` x 960-1040,
y 430-560), cuff weave stretch (`watch2` x 700-1300, y 0-900), pale wedge under the watch lugs (`watch` x 110-280,
y 650-740), gown flat chest panel (`gown` x 380-700, y 540-880), speckled shadow penumbrae (`knight` x 1000-1150,
y 500-900), Annotator flat coat and oversleeve (`ann-close` x 250-700, y 400-1080), camouflage-blotch gloves
(`ann-close` x 700-950, y 580-1000). New: edge band segment seams (`neartable` x ~120 and ~960, y 760-1080) and
marble-like knot lines on the slab face (`neartable` y 830-1080). Checked, not found: floating props, world-grid
materials, hand/piece or finger/cage penetration, HUD overlap (22 views).

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Hands to 7 (V4; also protects V3).** Cause: `ue5/tools/textures/skin.py` `soft()` (~line 159) blurs the bone-class
   masks, but the tone/grime layer is still thresholded after it, so its edge stays jagged (seatR). Change: apply the
   threshold before `soft()` (or smoothstep over 1-2 cm in the result), drop the cell blotches on the thumb, add 2 visible
   scars with a raised pink rim, clamp the nail albedo so no nail renders pink.
2. **Edge band seams and marble (table, V5).** Cause: `build_scene.py` C14b edge trims (~line 2710): eight `box()`
   segments each map the full 0..1 UV, so every segment restarts the scan and shows its knots at 2:1. Change: one mesh
   with world-aligned (box-projected) UVs along its length, or offset each segment's UV by k; use a straight-grain
   region of the scan for the slab face.
3. **Blood from the seat (blood/wear 7 -> 8).** Cause: `blood_decals()` sizes: board decals are 6-15 cm and mostly on
   the far half; `blood.py` `smear()` combs bristle lines. Change: 2-3 larger dark smears and drips on the near frame and
   the table edge between the hands (the reference's most visible blood), solid smear body with a ragged tail.
4. **Penumbra speckle (lighting).** Cause: not the SMRT sample count (32/16 in `DefaultEngine.ini` line 42-43 did not
   change `knight`/`kingb`): the lamp spot's large source radius in `spot()` (~line 2219) blurred by VSM. Change: smaller
   source radius on the lamp spot plus contact shadows, or `r.Shadow.Virtual.SMRT.ExtrapolateMaxSlopeLocal` lower; re-check.
5. **Gown chest panel.** Cause: the C15 fold normals did not change the island's albedo; the panel is a tint/AO step on
   a UV island in `gown_material()` (~line 2417). Change: match the island's base colour and AO to the rest, fade the
   seam with garment grime.
6. **Record wear (props 7 -> 8).** Cause: `paper_material()` (~line 733) and `ue5/tools/textures/forms.py` print a clean
   form. Change: a mug ring, thumb smudges, a fold crease and pencil moves written in the rows as the game proceeds.
7. **Annotator coat and gloves.** Cause: `MI_AnnotatorCoat` tint without visible weave at seat/close range (ann-close
   unchanged); skin.py `gloves` variant albedo noise. Change: garment.py jacket tile at higher normal strength; CC0
   leather scan for the gloves.
8. **Cuff weave and watch wedge.** Cause: WearFlatAlbedo does not touch the weave normal; the strap stub mesh. Change:
   fade the weave normal by WearMask.B; remove the stub.

## Character design

Caged patient: silhouette, cage, pose, dark olive jacket and now a darker, greyer face match the reference's read from the
seat; the remaining gap is surface filth (stains, crusted collar) and the warm crown up close. The Annotator matches
CHARACTERS.md (two-leaf riveted plate, checker eye grid, coif, ledger, gloves); his coat and gloves are unchanged this run
and remain the least finished materials.

# Earlier runs (summary)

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
