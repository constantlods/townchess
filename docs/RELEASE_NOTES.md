# TownChess 0.9.0 — Beta 1

The first beta of TownChess: a first-person horror chess game for Windows. You play from a seat at a scarred
table in Ward B, across the board from a caged patient (or the Annotator), with your own hands resting on the
table in front of you.

This build meets every criterion in `docs/BETA.md`, except the frame-rate check on the owner's own display
(S3; offscreen it passes).

## What you can do

- Play a full game of chess from the menu to checkmate, resignation or a draw, then a rematch, with clocks.
- Choose an opponent strength from novice to a Stockfish league (`sf1350` … `sfmax`; Stockfish is bundled).
- Two opponents: the caged patient and the Annotator, each with their own look and card.
- Move pieces by dragging them or by clicking the piece and then its square; promotion has its own card (Q/R/B/N keys work there).
- Look at the game record on the clipboard (Tab), with the opening's name.
- Pick your hands: dirty with sleeves and a watch (default), bare, dirty, scarred, tattooed, gloves, and more.
- Settings: graphics quality, view height, volume.
- A crashed or closed game core is restored at the same move.

## What changed since the last candidate

- **Hands:** veins and healed scars, nails with dirt under them, grime in the knuckle creases, and a leather watch strap.
- **The table:** a worn, scraped top with old cuts. Dried blood now reads as dark red soaked into the wood, not pale stickers.
- **The opponents:**
  - The patient wears a soiled olive gown and has a dirty, gaunt face.
  - The Annotator has a wool coat, a canvas oversleeve and leather gloves.
- **The pieces:** they look like turned boxwood, with grime in the recesses, chips, and blood on the white king. The knights are smooth.
- **The screen:**
  - A new patient card for you and icon buttons (Offer Draw, Resign, Settings).
  - The game record faces you and can be read from the seat, with a pencil on the clipboard.
- **Image quality:** sharper rendering (90 % resolution at Epic) and clean soft shadows.

## Requirements and install

See `docs/INSTALL.md`: Windows 10/11 64-bit, a DirectX 12 GPU (an RTX-class card for Epic quality with ray tracing),
and the VC++ runtime. Measured on an RTX 4070 Ti SUPER at 2560x1440 Epic: 70 fps average, 62 fps for the slowest 1 % of frames (offscreen;
not yet measured on a display).

## Known limitations

See `docs/KNOWN_LIMITATIONS.md`. The main ones:

- **Online play** needs a running TownChess server.
- **Shared body:** both opponents use the same MetaHuman body (LIM-011).
- **Missing previews:** the Hands menu has no preview thumbnails.
- **DLSS:** not available; TSR is used instead.
