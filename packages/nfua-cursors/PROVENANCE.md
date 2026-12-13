# Provenance of NFUA Cursors

**Who and when.** Drawn on 2026-11-19 by Claude (Anthropic's AI model, in a Claude Code
session) for NFUA OS. The project's owner reviews the result and decides whether it ships.

**How.** Every shape was drawn from a plain written description only ("a white arrow with a
black outline, tip at the top left", "a hand with the index finger up", "a ring with a turning
coloured head" ...), as coordinates typed into `tools/draw.py` on a 24-unit grid. That file
writes the SVG sources in `artwork/` (named `src/` until 2026-11-27); `build.py` renders them (librsvg through GdkPixbuf) and writes
the Xcursor files (xcursorgen, or its own writer). Nothing else went in:

- no existing cursor picture, theme, font or icon was opened, traced, measured, converted or
  copied: neither the cursors of any other operating system nor any other free theme;
- the proportions (an arrow about as tall as a classic 32 px one when the theme runs at 24 px,
  one-pixel outlines at 1x) are generic conventions of the classic desktop look, set here as
  numbers, not taken from a file;
- the cursor *names* (CSS names, X11 names, and the hash names Qt and other toolkits look up)
  are interface identifiers that programs ask for, not artwork. The list was written from
  general knowledge of what toolkits request and compared with the file names of a free theme
  installed on the build machine (names only; no picture of it was opened).

The busy grid (added the same day, on the owner's request) takes the idea of the NFUA logo,
3 x 3 squares, from that description; no logo file was opened. Its geometry and animation are
numbers in `tools/draw.py` and `build.py` like everything else.

The resize arrows were thinned the same day on the owner's request ("a bit more thin"): new
numbers in `tools/draw.py`, drawn the same way. The pointing hand's index finger was made
narrower on 2026-11-20 on the owner's request ("a bit less wide"): one new number, likewise.
The text beams were redrawn the same day on the owner's request (too wide, no space inside):
one solid thin stroke with a thin rim, new numbers in `tools/draw.py`.

On 2026-11-26 the sizes 30, 36, 40, 42 and 56 px were added (for the shell's scale steps):
rendered from the same sources by `build.py`; two new layout rules in the build (the fingers as
a row, the arrow's tail end kept on its slope) and their attributes in `tools/draw.py`; no
drawing changed and the earlier sizes' pictures are byte for byte the same.

**Licence.** The drawings and everything built from them: CC0 1.0 Universal. The code: The
Unlicense. Both texts are in `LICENSE`. No credit, notice or trademark requirement.

**Tools used to build** (not part of the work): Python 3, PyGObject, GdkPixbuf with librsvg,
xcursorgen (optional), Pillow (preview sheet only).
