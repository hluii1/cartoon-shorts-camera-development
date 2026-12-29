# EXPERIMENTAL PILOT 01. Not an approved release.
Do not install or merge. The pilot did **not** show that the camera module improves results.

- `ANALYSIS.md` why, what was ignored, framing, silence, next baseline
- `skill/` only the new files and the changed `SKILL.md` (lines 29 and 79 point to `PROCEDURE.md`); this is not a complete skill
- `eval/` briefs, rubric, headroom script, `results/` (videos, contact sheets, scene code), `evidence/`
- `IMPROVEMENTS.md` known technical issues, not fixed
- `MANIFEST.md` sizes and SHA-256 hashes

t1 reveal/original, t2 reveal/module, t3 comedy/original, t4 comedy/module. For blind scoring, watch before reading the analysis.

Not included: the engine, the original skill, and `camera_rig.h` (unchanged, see `../../v2/camera/camera_rig.h`; copy it beside `t4_comedy.cpp` or `closeup_headroom.cpp` to build). Scene files were run as `reveal.cpp` / `comedy.cpp`, with the timing file as `comedy_timing.txt`.
