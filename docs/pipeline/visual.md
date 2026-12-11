# Visual judge report (stage 2)

Latest: **run 16 (2026-12-10, `193ec01`)**: average **7.13** (run 15 7.13, no row moved); every row >= 7; V3 met, V4 met; V5 not met (5 defects).
History (averages): baseline 2026-10-13 5.53, run 6 6.00, run 7 6.27, run 9 6.60, run 10 6.60, run 11 6.87, run 12 6.93, run 13 7.07, run 14 7.00, run 15 7.13, run 16 7.13.

# Run 16 (2026-12-10): judge re-score after C17/C18

Branch `chore/game-studios-framework`, build `193ec01` (C18 merged). No build PC used. Evidence:
`docs/graphics/judge/run16-*.jpg` (1920x1080; all coordinates below are in these), same 22 views as run 15. **Main and
Black rows are scored from the game-path frames** (TSR 90 %); `main`/`main-gp` are a different position from run 15.
**Every close-up changed very little:** mean luma difference vs run 15 is 0.8-1.6 in all 17 close-ups (topL 0.8,
seatR 1.0, kingb 1.0, watch2 1.2, watch 1.4, ann-close 1.4, knight 1.6). Each claimed C18 change was checked side by side
with run 15 (scratch crops); findings below say which ones show.

| Frame | Mean (ref 26.62) | p95 (ref 97.1) | r/g (ref 1.443) | g/b (ref 1.619) | Detail (V2; ref 12.94) |
|---|---|---|---|---|---|
| Main, game path | 28.50 | 95.2 | 1.440 | 1.653 | **11.73** (run 15 11.71) |
| Main, full res | 28.55 | 95.5 | 1.441 | 1.657 | 11.98 (run 15 11.97) |
| Black, game path | 26.97 | 90.5 | 1.447 | 1.646 | **11.31** (run 15 11.33) |
| Black, full res | 27.10 | 91.7 | 1.445 | 1.650 | 11.58 (run 15 11.60) |

Metrics flat; tone and colour at the reference.

## Findings first (evidence)

1. **Scars: visible improvement.** The `topL` scars are no longer smooth pale worm-stripes: they are pinkish-brown,
   matte and broken along their length (x 720-790, y 710-780; x 730-780, y 920-1050). The puckered edge and stitch ticks
   are not resolvable at this capture scale.
2. **Watch: case duller, the wedge is no longer pale.** The case and lugs no longer glow (`watch` x 0-290, y 530-700);
   the flat plate under the crown is now dark (x 110-280, y 650-740) but is still there: a flat wedge clipping into the
   wrist with no band continuing round it in this view.
3. **Claimed but not visible in the evidence:**
   - thumbnails: still flat bright cream plates with a hard rim, at most marginally darker (`seatR` x 575-650,
     y 780-910; `seatL` x 1295-1370, y 725-850);
   - cuff fold: the stretched weave along the fold is unchanged (`watch2` x 800-1250, y 200-800);
   - penumbra speckle: the king's shadow edge on the game path is as grainy as run 15 (`kingb` x 850-950, y 600-720),
     also `knight` x 1000-1150, y 500-900, `pieces` x 340-460, y 190-290; Lamp_Key 2.5 -> 1.2 cm made no visible change.
4. **Annotator coat: weave now visible, with new aliasing.** Up close a fine wool texture shows on the coat (`ann-close`
   x 250-700, y 400-750), but the oversleeve's top is a hard-edged flat band (x 360-625, y 750-850). From the seat
   (`ann-main`), the oversleeve twill renders as a coarse **dot-screen moire** (x 760-830 and 980-1080, y 470-540;
   present in run 15 too, now noticed under the strict pass) and a blue-grey stripe crosses the upper arm
   (x 740-840, y 380-410).
5. **Strict pass, no new issue found** in `main`, `main-gp`, `black`, `black-gp`, `board`, `pieces`, `neartable`,
   `clipboard`, `gown`, `opponent`, `hands`, `nails`, `seatL`, `seatR` beyond those listed. The lit edge-band lip at the
   bottom of both seat views (x 520-1440, y 1020-1045) reads as wood, slightly bright.

## Scores (0-10 vs the reference; main/Black from the game path)

| Element | Run 15 | Run 16 | Change | Evidence |
|---|---|---|---|---|
| Opponent: face | 7 | 7 | same | Unchanged |
| Opponent: body/pose | 7 | 7 | same | Steepled hands at the cage |
| Opponent: clothing | 7 | 7 | same | Unchanged |
| Mask | 7 | 7 | same | Hammered iron cage; no rust |
| Player hands | 7 | 7 | same+ | Scars now matte, ragged; thumbnails unchanged (findings 1, 3) |
| Pieces | 8 | 8 | same | Unchanged |
| Board | 7 | 7 | same | Unchanged |
| Blood / wear | 7 | 7 | same | Unchanged |
| Table | 7 | 7 | same | Unchanged |
| Props / clutter | 7 | 7 | same+ | Watch case duller (finding 2) |
| Environment | 8 | 8 | same | Unchanged |
| Lighting | 7 | 7 | same | Penumbra speckle unchanged (finding 3) |
| Camera / composition | 7 | 7 | same | Unchanged |
| UI / HUD | 7 | 7 | same | Unchanged |
| Black-seat view (gp) | 7 | 7 | same | Unchanged |
| **Average** | **7.13** | **7.13** (107/15) | 0 | Every row >= 7; two at 8 |

**V3 (every row >= 6 and average >= 7): met** (7.13).

**V4 (hands >= 7: veins, dirt, nails in a close-up): met, 7.** Scars improved; thumbnails still the weak point.

**V5 (no placeholder/broken asset): not met: 5 defects remain.** Fixed since run 15: worm-stripe scars; the lug wedge
is no longer pale. Remaining, strict pass over all 22 views:
1. Flat bright cream thumbnails with a hard rim (`seatR` x 575-650, y 780-910; `seatL` x 1295-1370, y 725-850).
2. Stretched weave along the rolled cuff fold (`watch2` x 800-1250, y 200-800).
3. Flat wedge under the watch crown clipping into the wrist, now dark (`watch` x 110-280, y 650-740).
4. Speckled shadow penumbrae at the piece bases on the game path (`kingb` x 850-950, y 600-720; `knight` x 1000-1150,
   y 500-900; `pieces` x 340-460, y 190-290).
5. Annotator coat/oversleeve: dot-screen moire from the seat (`ann-main` x 760-830 and 980-1080, y 470-540), a blue-grey
   stripe on the upper arm (`ann-main` x 740-840, y 380-410), a hard-edged flat oversleeve top (`ann-close` x 360-625,
   y 750-850).
Checked, not found: floating props, world-grid or missing materials, hand/piece or finger/cage penetration, HUD overlap.

## Top 8 fixes (payoff per effort; cause in code; free assets or code only)

1. **Annotator oversleeve moire (V5).** Cause: the twill duck scan is tiled so fine that at seat distance it aliases
   (no mip bias / sharpen on that texture); the coat's colour variation map has a stripe at the upper arm. Change: lower
   tiling (one twill repeat ~3-4 mm on screen at the seat), TextureGroup with proper mips, blur the colour-variation
   mask; soften the oversleeve's top edge with a fold or seam normal.
2. **Penumbra speckle (V5, lighting).** Cause: neither SMRT 32/16 nor the 1.2 cm source radius changed it, so it is not
   VSM sampling; likely the screen-space contact/shadow dither resolved by TSR at 90 %. Change: test `r.ContactShadows`
   off/on and `r.Shadow.Virtual.SMRT.*` back to defaults in one A/B capture of `kingb` on the game path, then change the
   one setting that moves it.
3. **Thumbnails (V5, hands 7 -> 8).** Cause: `ue5/tools/textures/skin.py` thumb nail plates still near-white with a hard
   rim; the C18 darkening did not reach the rendered value (check that the thumb's nail mask is covered by the change).
   Change: thumb plate albedo ~0.35 grey-yellow, grime gradient to the free edge, soft rim, roughness 0.5.
4. **Cuff fold weave (V5).** Cause: the fold flattening does not reach the captured fold in `watch2` (mask or UV region
   mismatch). Change: verify the WearMask.B region on the rolled cuff in UV space and fade the weave normal there.
5. **Watch wedge (V5).** Cause: the strap stub mesh under the crown. Change: remove it or wrap the band fully round the
   wrist.
6. **Blood from the seat (blood/wear 7 -> 8).** Larger dark smears and drips on the near frame and table edge.
7. **Record wear (props 7 -> 8).** Mug ring, smudges, crease, pencilled moves.
8. **Jacket filth (clothing 7 -> 8).** Collar and cuff grime, sweat darkening, a dried drip from the cage.

## Character design

Caged patient: silhouette, cage, pose, dark folded jacket and darker face match the reference from the seat; the gap is
surface filth. The Annotator matches CHARACTERS.md (two-leaf riveted plate, checker eye grid, coif, ledger, leather
gloves); his coat now has visible weave up close, but the oversleeve aliases from the seat.

# Earlier runs (summary)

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
