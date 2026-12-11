# Beta criteria

The owner asked for the build to be carried "all the way till the build is in beta phase". Beta means: a complete,
stable game a stranger could install and play, that looks like the reference image (docs/reference/concept-reference.jpg)
in its main view, with no known bug that breaks a game. Every item below has a check that can fail; an item counts as
met only with the evidence named in its row (a test result, a measurement, or a screenshot the visual judge scored).

Status is kept in the table; the lead updates it after each milestone and the oversight stage audits it.

## Gameplay and rules

| # | Criterion | Check | Status |
|---|---|---|---|
| G1 | Rules engine complete and the only authority | `npm test` with TC_STOCKFISH: all pass, count never drops; chess guardian run without open rules bugs | met 2026-12-11 on c0d7039: 478 passed + 1 skipped on Linux (the real-Stockfish suite needs TC_STOCKFISH); on the build PC with TC_STOCKFISH 478 passed + 1 skipped by design on win32 (sidecar engine test); 479 in total, the count never dropped. Two uci tests made host-independent (2026-12-11); met (479/479) |
| G2 | Every input path works in the packaged game | UE autotests cpu, drag, keys, promo, rematch, reconnect all pass on the current code | met 2026-12-11 on c0d7039 (v0.9.0; gate-2026-12-11.txt): cpu 58/58, drag 8/8, keys 13/13, rematch 8/8, promo 8/8, reconnect 142/142; met 2026-12-09 on 0c29529 (candidate 3, C13; gate-2026-12-09-c.txt): cpu 94/94, drag 8/8, keys 13/13, rematch 8/8, promo 8/8, reconnect 61/61; met 2026-12-09 on 796a069 (candidate 2; gate-2026-12-09-b.txt): cpu 268/268, drag 8/8, keys 13/13, rematch 8/8 (rerun: the gate run had not started them, fixed in 419f2c5), promo 8/8, reconnect 40/40; met 2026-12-09 on 4f971d9 (beta candidate; gate-2026-12-09.txt): cpu 50/50 (to checkmate), drag 8/8, keys 13/13, rematch 8/8, promo 8/8 (rerun with its start FEN: the first gate run omitted it, 5/8), reconnect 31/31 (killed at ply 12, no orphan core); met 2026-10-16 on 5473d2d (C8m; gate-2026-10-16.txt): cpu 166/166, drag 8/8, keys 13/13, rematch 8/8, promo 8/8, reconnect 28/28; 2026-10-15 on 8d71234 (C5; gate-2026-10-15.txt, autotest-suite-2026-10-15.json): cpu 114/114, drag 8/8, keys 13/13, rematch 8/8, promo 8/8, reconnect 76/76; and 2026-10-14 on f086766 (gate-2026-10-14.txt): cpu 70/70, drag 8/8, keys 13/13, rematch 8/8, promo 8/8, reconnect 103/103 (killed at ply 12, no orphan core); earlier 2026-10-06 run also met |
| G3 | Opponents at every level, incl. the Stockfish league | packaged smoke vs `sf1600` passes; levels novice..sfmax listed in the menu | met 2026-10-06: packaged `-tcsmoke=16 -tcauto=cpu:sf1600:w:untimed` vs the Annotator: 16/16 plies, 0 failures, no Stockfish process left |
| G4 | A full game from menu to checkmate/resignation/draw to rematch, with clocks | autotest cpu (full game) + rematch; end card shows the result | met: cpu full game 52/52 (to checkmate) + end card after resignation with Rematch/Leave and the record clipboard (docs/evidence/end-card.jpg) + rematch 8/8 |
| G5 | Game record on the clipboard (Tab), opening name | keys autotest (Tab) + screenshot | met |

## Stability and performance

| # | Criterion | Check | Status |
|---|---|---|---|
| S1 | Packaged build starts on a clean launch and plays | `test_package.ps1`: smoke 12/12, Job Object pass, Defender 0 | met 2026-12-11 on c0d7039 (v0.9.0): smoke 12 plies, 0 failures, D3D12; Job Object PASS; Defender 0; met 2026-12-09 on 0c29529 (candidate 3): smoke 12 plies, 0 failures, D3D12, 0 leftover; Job Object PASS; Defender 0; met 2026-12-09 on 796a069: smoke 12 plies, 0 failures, D3D12; Job Object PASS; Defender 0; met 2026-12-09 on 4f971d9: smoke 12 plies, 0 failures, D3D12, no leftover; Job Object PASS; Defender 0 detections; met |
| S2 | Long play without errors | 10 consecutive packaged CPU-vs-engine games (autoplay), 0 desyncs, 0 crashes, no leaked processes | met 2026-12-11 on c0d7039 (v0.9.0): PASS 10/10, 0 leftover (beta-checks-2026-12-11.json); met 2026-12-09 on 0c29529 (candidate 3): PASS 10/10, 0 leftover (beta-checks-2026-12-09-c.json); met 2026-12-09 on 796a069: PASS 10/10, 0 leftover (beta-checks-2026-12-09-b.json); met 2026-12-09 on 4f971d9: beta_checks PASS 10/10, 0 leftover processes (beta-checks-2026-12-09.json); met 2026-10-16 on 5473d2d: beta_checks 10/10 checkmates (beta-checks-2026-10-16.json); 2026-10-15 on 8d71234: beta_checks 10/10 (9 checkmates, 1 repetition, beta-checks-2026-10-15.json); 2026-10-14 on f086766: beta_checks 10/10 checkmates, 0 failures, 0 leftover processes (docs/evidence/beta-checks-2026-10-14.json); also 2026-10-06 |
| S3 | Frame rate | packaged build at 2560x1440, Epic + hardware RT on the RTX 4070 Ti SUPER: average >= 60 fps, 1% low >= 45 over a 60 s game (`stat unit`/CSV profiler) | partial 2026-12-11 on c0d7039 (v0.9.0): 70.4 / 62.4 at 2560x1440 offscreen (Epic 90 %); the presented run on the owner's display is the one check left; partial 2026-12-09 on 0c29529 (candidate 3, Epic now at 90 % screen percentage for V2): 68.5 / 61.2 at 2560x1440 offscreen, inside 60 / 45; still no presented run on the owner's display; partial 2026-12-09 on 796a069: 82.8 / 74.5 at 2560x1440 offscreen; partial 2026-12-09 on 4f971d9: perf game 82.6 / 74.2 at 2560x1440 offscreen; still no presented run on the owner's display; partial: offscreen at Epic 83% screen percentage: 81.0 / 73.2 in the 2026-10-16 gate (5473d2d); 81.4 / 72.7 in the 2026-10-15 gate (8d71234); 82.3 / 71.7 (D1 run, 35e9730) and 73.1 / 51.0 in the gate's perf game after 10 games (f086766), repeated twice alone: 79.8 / 65.4 and 81.2 / 71.4 (the gate's 1% low is a run-to-run outlier, likely PSO/shader hitches: no shipped PSO cache yet, RENDERER_AUDIT D9); no present/vsync cost; a presented run on the owner's display is still needed |
| S4 | Recovers from a core crash and from a restored game | reconnect test + smoke with a journal-restored game | met 2026-10-06: killed at ply 12 (TerminateProcess), no orphan core, restored at the same ply/FEN, played on to checkmate (100/100); packaged smoke resigns a restored game and plays its own |

## Look (measured against the reference's main gameplay panel)

| # | Criterion | Check | Status |
|---|---|---|---|
| V1 | Exposure and grade | default view: mean luminance 24-30 (ref 26.6), 95th percentile <= 105 (97), red/green 1.38-1.50 (1.44), green/blue 1.55-1.70 (1.62) | met 2026-12-08 (run 9, e5c4090 content, full-res seat captures): main 27.9 / p95 95.7 / r/g 1.486 / g/b 1.678; Black 26.5 / 90.2 / 1.496 / 1.677 (docs/graphics/judge/run9-metrics.json). C10 alone had pushed r/g 1.507, g/b 1.722 out of range; C11 Rim/Window_Cold 900 lm restored it. Earlier: pass 64 |
| V2 | Detail and wear | fine detail (mean abs Laplacian at 1045 px) >= 11.5 (ref 12.9) | **met** on the default (main) view 2026-12-10 (judge run 15, b229169, run15-metrics.json): main full res 11.97, game path 11.71; Black seat full res 11.60, but Black game path 11.33 (it drifted from 11.57 in run 11 as noise was removed: penumbra speckle, pale blood stickers, striped edge band). **met** 2026-12-09 (judge run 11, c1f8f09, docs/graphics/judge/run11-metrics.json): game path (TSR at 90 %) main 11.93, Black 11.57; full res main 12.14, Black 11.79. From C13: table-top wear overlay decals, Tonemapper.Sharpen 1.0, Epic 83 -> 90 %, piece wood/grime; checked as real structure, not sparkle (judge run 11 found no new noise defect). Earlier: run 9 main 10.72, Black 10.44; run 10 game path 10.28 / 9.83 |
| V3 | Visual judge | every row of docs/pipeline/visual.md >= 6/10, average >= 7/10 | **met** 2026-12-10: judge run 15 (b229169) average 7.13 (107/15), every row >= 7 (pieces and environment 8); first met in run 13 (7.07); docs/pipeline/visual.md |
| V4 | Hands like the reference | player hands show veins, dirt, nails in a close-up; judge score >= 7 | **met** 2026-12-10: judge run 15 hands 7: raised veins with a cool core, three healed scars, grey-yellow nails with dirty free edges, knuckle grime, all reading in close-up; V5 items on the hands remain (cream thumbnails, smooth scars) |
| V5 | No placeholder or broken asset in any view | judge finds none (floating props, world-grid materials, clipping) in the main view, Black seat, close-ups | **met** 2026-12-11: judge run 18 (788ee92) found no placeholder or broken asset in 21 views (main, Black, both game paths, 17 close-ups); the last defects (penumbra speckle, then stair-stepped shadow edges) fixed by the VSM local-light dither 0.3 and LOD bias -1.5, set for Epic by TCGame.cpp since c0d7039 (same look, f1 capture); run 17 fixed thumbnails, cuff fold, watch strap, Annotator oversleeve/stripe/edge |

## Content and UX

| # | Criterion | Check | Status |
|---|---|---|---|
| C1 | Two opponents with distinct designs | caged patient, the Annotator; menu switch | met |
| C2 | Hand customization (reference panel) | at least: bare, dirty, scarred, sleeves, watch, gloves; remembered | met 2026-10-06, pending the judge: menu "Hands" cycles dirty+sleeves+watch (default, the reference panel), bare, dirty, scarred, tattooed, gloves, sleeves, watch, gloves+sleeves; remembered (GameUserSettings); skins are material swaps (render passes 53-64), sleeves/watch attached props; 66-main.jpg shows the default |
| C3 | Menu, settings and HUD like the reference | find-a-game, time control, strength, opponent, hands, quality preset, view height, volume; end card; promotion card | met: docs/evidence/settings-panel.jpg (Volume, Graphics, View height), menu-credits.jpg (FIND A GAME, options, Hands, Settings), end-card.jpg; promotion card in the promo test; keys 13/13 drives the settings panel |
| C4 | Sound | piece move/capture; ambience; end-of-game sting | met: own synthesis (clack.py, ambience.py: 29 s ward loop, 4 s sting), volume in Settings |
| C5 | Credits and licences in game and in docs | FREE_ASSETS.md complete; a credits line in the menu | met: credits line on the menu (docs/evidence/menu-credits.jpg); FREE_ASSETS.md lists every download and generator |

## Release

| # | Criterion | Check | Status |
|---|---|---|---|
| R1 | Install notes for a player | docs/INSTALL.md: requirements, VC++ runtime, launch, known issues | met (docs/INSTALL.md) |
| R2 | Known limitations current | KNOWN_LIMITATIONS.md has no stale entry; every open bug has a severity | met 2026-12-09: LIM-011 re-checked on the C13 build (Annotator close-up: still no oversleeves, entry dated and kept open, Low); every open entry has a severity; LIM-016 resolved 2026-12-08 |
| R3 | Beta build on the build PC | `C:\TownChess\builds\Development\Windows` passes S1 and the pipeline signs off; PR #1 body lists the beta status | **BETA 1 (v0.9.0) packaged 2026-12-11 from c0d7039** at `C:\TownChess\builds\Development\Windows`: through the gate (G2, S1, S2 pass; S3 offscreen 70.4 / 62.4), judge run 18 7.13 with V1-V5 met, release code review (no blocker; its config finding fixed in c0d7039). Open: the S3 presented run on the owner's display; beta CANDIDATE 3 packaged 2026-12-09 from 0c29529 (C13: table wear, blood, opponent stains, HUD card/icons, clipboard, wood pieces, hands; Epic 90 %) at `C:\TownChess\builds\Development\Windows`, through the gate (G2, S1, S2 pass; S3 offscreen 68.5 / 61.2); supersedes candidate 2. Not the beta: V3-V5 not met (judge run 11: 6.87); beta CANDIDATE 2 packaged 2026-12-09 from 796a069 (C12: hands, gown, blood, table, white pieces) at `C:\TownChess\builds\Development\Windows`, through the gate (G2, S1, S2 pass; S3 offscreen); supersedes candidate 1 (4f971d9). Not the beta: V2-V5 not met (judge run 10: 6.60) |

## Owner requests tracked beyond the beta list (oversight run 4)

| Request | Where it stands |
|---|---|
| Keep improving mouse/drag feel ("still work on improvements if they are there") | Drag/drop, 0.2 s moves, hover, snap-back done (owner: "way better"); legal-move markers already show while dragging and the carried piece lifts 2.5 cm; open ideas: a contact shadow under the carried piece, drag inertia |
| An online opponent sees the hands/character you chose | Not built: needs the chosen look in the protocol (PLAYER_LOOK) and a remote-player avatar; post-beta |
| The reference's BOARD ENVIRONMENTS panel (Institutional Oak, Basement Table, Examination Room, ...) | Not built: one room exists; post-beta (each environment is a level variant) |

Nothing is published or shipped outside the owner's PC and the GitHub branch without the owner's say-so.
