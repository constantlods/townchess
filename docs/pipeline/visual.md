# Visual judge report (stage 2)

Latest: **run 17 (2026-12-10, `8553f27`)**: average **7.13** (no row moved); every row >= 7; V3 met, V4 met; **V5 not met: 1 defect** (serrated shadow edges in close-ups).
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13, run 16 7.13, run 17 7.13.

# Run 17 (2026-12-10): judge re-score after C19

Branch `chore/game-studios-framework`, build `8553f27` (C19 merged). No build PC used. Evidence:
`docs/graphics/judge/run17-*.jpg` (1920x1080; all coordinates below are in these), same 22 views. **Main and Black rows
are scored from the game-path frames** (TSR 90 %); `main`/`main-gp` are a different position from run 16. Mean luma
difference vs run 16: 0.8-2.2 in the close-ups (ann-close 2.2, watch2 2.0, knight 1.9). Every claimed C19 change was
checked side by side with run 16 (scratch crops); all of them show this time.

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.34 | 94.8 | 1.441 | 1.654 | **11.93** (run 16 11.73) |
| Main, full res | 28.32 | 94.6 | 1.441 | 1.656 | 12.14 (run 16 11.98) |
| Black, game path | 26.98 | 89.9 | 1.445 | 1.649 | **11.61** (run 16 11.31) |
| Black, full res | 27.32 | 92.1 | 1.445 | 1.652 | 11.87 (run 16 11.58) |

Detail +0.2/+0.3 on the game path (crisper shadow edges); tone and colour at the reference.

## Findings first (evidence)

1. **Penumbra speckle gone.** The grainy dither at the piece-shadow edges has disappeared (`kingb` x 850-950,
   y 600-720; `knight` x 1000-1150, y 500-900; `pieces`), consistent with `r.Shadow.Virtual.SMRT.TexelDitherScaleLocal=0`
   (`DefaultEngine.ini` line 42). Edges are now crisp with a thin soft fringe.
2. **New: serrated shadow edges on curved surfaces (close-up only).** Where a shadow edge crosses a curved or relief
   surface it is stair-stepped like torn paper: the king's base ring (`kingb` x 900-1000, y 350-650, both bands) and the
   Annotator's rivet strip shadow on the plate (`ann-close` x 990-1030, y 20-420). Not visible from either seat
   (`main-gp`/`black-gp` piece shadows read clean).
3. **Thumbnails fixed.** Darker grey-brown plates, no longer bright cream (`seatR` x 575-650, y 780-910; `seatL`
   x 1295-1370, y 725-850); the right thumbnail still has a firm rim but reads as nail.
4. **Cuff fold fixed.** The stretched bluish weave along the rolled fold is replaced by flat cloth (`watch2` x 800-1250,
   y 200-800); a faint residual streak and a tiny dark crease at the fold's lower end (x 1050-1100, y 800-830) are within
   normal cloth.
5. **Watch strap fixed.** The flat wedge under the crown is now a worn leather strap running under the wrist (`watch`
   x 110-280, y 640-760).
6. **Annotator fixed.** The oversleeve is plain soiled tan with no dot-screen moire from the seat (`ann-main` x 760-830
   and 980-1080, y 470-540), the upper sleeve is folded dense cloth (no blue-grey stripe; `ann-close` x 250-700,
   y 630-1080), and the oversleeve starts inside the coat cuff (no hard-edged top).
7. **Strict pass** over `main`, `main-gp`, `black`, `black-gp`, `ann-main`, `board`, `pieces`, `knight`, `kingb`,
   `neartable`, `clipboard`, `gown`, `opponent`, `hands`, `nails`, `seatL`, `seatR`, `topL`, `watch`, `watch2`,
   `ann-close`: no other placeholder or broken asset. Captured pieces beside the board (`black-gp` black rook x 450-510,
   y 515-610) are gameplay, not a defect.

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 16 | Run 17 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Unchanged |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | Unchanged |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 7 | 7 | same+ | Thumbnails fixed, cuff fold flat (findings 3, 4) |
| Pieces | 8 | 8 | same | Unchanged; shadows crisper |
| Board | 7 | 7 | same | Unchanged |
| Blood / wear | 7 | 7 | same | Unchanged |
| Table | 7 | 7 | same | Unchanged |
| Props / clutter | 7 | 7 | same+ | Leather watch strap (finding 5) |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Speckle gone; serrated edges up close (findings 1, 2) |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same+ | Detail 11.61 |
| **Average** | **7.13** | **7.13** (107/15) | 0 | Every row >= 7; two at 8 |

**V3 (every row >= 6 and average >= 7): met** (7.13).

**V4 (hands >= 7: veins, dirt, nails in a close-up): met, 7.**

**V5 (no placeholder/broken asset): not met: 1 defect.** Fixed since run 16: speckled penumbrae, bright thumbnails,
stretched cuff weave, watch wedge, Annotator moire/stripe/hard oversleeve top. Remaining (strict pass, all 22 views):
1. Serrated, stair-stepped shadow edges on curved surfaces in close-ups (`kingb` x 900-1000, y 350-650; `ann-close`
   x 990-1030, y 20-420); not visible from the seats.
Checked, not found: floating props, world-grid or missing materials, stretched UVs, hand/piece or finger/cage
penetration, HUD overlap.

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Serrated shadow edges (V5, last defect).** Cause: with `r.Shadow.Virtual.SMRT.TexelDitherScaleLocal=0`
   (`DefaultEngine.ini` line 42) the VSM page texels are no longer dithered, so their stair-steps show where the shadow
   edge runs across a curved receiver at close range. Change: a small value (0.2-0.3) instead of 0, or
   `r.Shadow.Virtual.ResolutionLodBiasLocal` -1 for the lamp spot (finer pages), then A/B `kingb`, `ann-close` and
   `knight` on the game path for both speckle and steps.
2. **Blood from the seat (blood/wear 7 -> 8).** `blood_decals()`: larger dark smears and drips on the near frame and table
   edge between the hands; solid smear bodies in `blood.py` `smear()`.
3. **Record wear (props 7 -> 8).** `paper_material()` / `forms.py`: mug ring, smudges, crease, pencilled moves.
4. **Jacket filth (clothing 7 -> 8).** `gown_material()`: collar and cuff grime, sweat darkening, a dried drip from the
   cage.
5. **Face and mask (7 -> 8).** `patient_face_bc()`: crown grime and stubble; rust in the cage's joints.
6. **Hands (7 -> 8).** `skin.py`: deeper crease grime and one bloodied cuticle; thumbnail rim softer.
7. **Board smears.** `blood.py` `smear()` still combs parallel bristle lines (`board` x 350-540, y 300-390).
8. **UI card (7 -> 8).** Patient card texture detail and a faint stain on the HUD panels to match the reference's grit.

## Character design

Caged patient: silhouette, cage, pose, dark folded jacket and darker face match the reference from the seat; the gap is
surface filth. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker eye grid, coif, ledger, leather
gloves, dark coat with folded sleeves and a soiled tan oversleeve) and no longer shows a material defect.

# Earlier runs (summary)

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
