# Camera module version history

**Latest: v2. Ready for review. Not approved for installation.** Nothing has been installed; engine/ and the original project are unchanged. Times are Manila time.

## v1: created 2026-12-26
- **Changes:** first delivery. Camera documents, `camera_rig.h`, three examples, a 5-line SKILL.md patch.
- **Bugs fixed:** none (first version).
- **Tests performed:** contact sheets and half-size previews of the three examples; a bad camera raised four kinds of warning; patch applied to a clean copy.
- **Incomplete:** full-size render, narration, captions, real GPU, Windows/macOS, pickup by a fresh Claude Code session, cars with the helpers, partial arcs, high/low angles.
- **Status:** superseded by v2. Kept for history; do not install.
- **About these files:** the v1 ZIP and videos were overwritten in the workspace when v2 was built under the same names. For this archive:
  - Module sources: from a surviving copy of the v1 camera folder. ZIP re-made.
  - Patch: reconstructed by restoring the v1 wording of one line.
  - Report: restored from its printed text.
  - Videos: re-rendered from the v1 sources. Reveal and comedy frames match saved v1 samples by eye. They are not proven byte-identical to the first delivery.

## v2: created 2026-12-27
- **Changes from v1:**
  - Patch: "One line per story beat, with beats grouped into continuous takes." Beat length is a guideline, not a cut.
  - Reveal: Ivy larger in the pullback, tighter bird ring, three pigeons take off when she jumps.
  - Comedy hold: larger heads, dark tree gone, Gus starts fully out of frame, headroom in close-up. Acting times, camera slide times and cut unchanged.
  - Documents: new limits in `quality.md` and `techniques.md`.
  - Walking one-take: unchanged (video byte-identical to the re-rendered v1).
- **Bugs fixed:**
  - Contradiction between "one line per shot" and multi-beat takes.
  - `glide()` accepted empty or badly ordered keys (crash or undefined result); it now stops with a clear error.
  - `rig::Key` clashed with the engine's `rk::Key`; renamed `rig::CamKey`.
  - v1 report put Ivy's pullback head size at about 15 %; by camera geometry it was about 12 % (now about 16 %).
- **Tests performed:** bad-key cases; repeated positions and zigzags; framing checks on a keyed jump, `duck` and `sitFloor`; three previews rendered with no camera warnings; stills and sampled frames inspected.
- **Incomplete:** everything listed as incomplete for v1, plus `stunt`, shockwave throws, `sitDown`/`getIn` framing; the "object hides a head" warning has never triggered; videos not watched in real time.
- **Status:** ready for review. Installation waits for your approval.

## Known limitations (both versions unless noted)
- Characters are flat front-facing cards: no side or back views, over-the-shoulder or true orbits.
- The engine does not expose the posed head position. Framing checks are wrong for crouching and sitting.
- No camera speed limit; no automatic collision detection; no built-in tracking or splines.
- Pigeons can only peck, look about or take off.
- Checks see only listed heads and boxes, and run only when a shot is built.
