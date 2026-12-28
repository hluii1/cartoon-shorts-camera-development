# Camera archive errata, v1 and v2

Revision r1, 2026-12-28 (Manila).

These correct wording in historical files. The original files are left as they were, and no source code has changed. Evidence: [verification report](CAMERA_ARCHIVE_VERIFICATION_v1-v2_r1.md), findings F5 to F7.

## E1. Close-up headroom did not increase (F6)
**Affected**
- `v2/CAMERA_REPORT_v2.md`, line 12: "Close-up has space above the hair."
- `VERSION_HISTORY.md`, line 21: "headroom in close-up", listed as a change.

**Correct:** the v2 final close-up has **less** space above Max's hair than v1. At 7.0 s it is about 11 % of the picture height in v2 and about 19 % in v1 (measured by eye from the previews). v2 is a tighter close-up.

## E2. Ivy does not jump (F7)
**Affected**
- `v2/CAMERA_REPORT_v2.md`, line 11: "when she jumps (4.45 s)".
- `VERSION_HISTORY.md`, line 20: "when she jumps".
- `v2/camera/examples/reveal.cpp`, line 24 (comment): "when she jumps at the sight of them".

**Correct:** Ivy's position does not rise. At 4.35 s her face changes to `shock` with a `pop` (line 20). Three pigeons take off at 4.45 s (line 31).

Other uses of "jump" in the v2 report (lines 26 and 36) mean a keyed character jump test and a hard cut in the video. They are not affected.

## E3. The silence is 1.95 s, not under 1 s (F5)
**Affected**
- `v1/CAMERA_REPORT_v1.md`, line 43: "keeps the silent hold under 1 second".
- `v1/camera/examples/comedy_hold.cpp`, line 2 (comment): "The silent hold is under a second".
- `v2/camera/examples/comedy_hold.cpp`, line 2 (same comment).

**Correct:** Max's talking is keyed off at 2.4 s (line 27) and he reacts at 4.35 s (line 28), so **1.95 s** passes without speech. Only the part where the camera is also still, 3.4 s to 4.35 s, is under 1 s (0.95 s).

Whether 1.95 s is the right comic timing is undecided. The one-second guidance in the skill concerns silences kept in narration, and these examples have no narration.
