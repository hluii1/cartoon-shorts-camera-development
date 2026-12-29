# Technical improvement list (not approved, nothing changed)
Paths are under `work/cartoon-shorts/camera/` (same content as archive `v2/camera/`).

| Id | Issue | Where |
|---|---|---|
| T1 | A camera position that is not a number produces no warning | `camera_rig.h:66-99` (`check`) |
| T2 | `step` is not validated; 0 or negative hides problems | `camera_rig.h:57, 72-74` |
| T3 | `glide` accepts a non-number position or query time, a non-number single key, and infinite time | `camera_rig.h:17-24` |
| T4 | Comment says a jump is not followed; `quality.md:26` says a jump keyed as `.at` is | `camera_rig.h:47` |
| T5 | Field-of-view change is not noted in the move table | `techniques.md:9`, `examples/reveal.cpp:38` |
| T6 | "Silent holds under a second" conflicts with the owner's decision; overridden in `comedy_and_reactions.md` | `planning.md:38`, `examples/comedy_hold.cpp:2`, `../reference/story.md:83` |
