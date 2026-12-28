# Camera module: build report (proposal, not installed)

## Created
| Item | Contents |
|---|---|
| `camera/CAMERA.md` | Director's decisions, continuous-by-default, front-facing character rule |
| `camera/planning.md` | Beat sheet, one take in code, continuity, reveals, comedy |
| `camera/techniques.md` | Moves mapped to code, each marked tested, existing or untested |
| `camera/quality.md` | Preview order, what the warnings cover and miss |
| `camera/engine_roadmap.md` | Unsupported features |
| `camera/camera_rig.h` | Technical helpers only: glide, feet, head, check |
| `camera/examples/` | walk_one_take (8 s), reveal (6 s), comedy_hold (7.8 s, one cut) |
| `SKILL_integration.patch` | Separate change to the master SKILL.md: 5 lines |

The patch: beats are not automatic cuts; read CAMERA.md before the shot list; a shot function may hold several beats; pointer to the module; deliberate comic holds are exempt from the "pictures look the same" rule.

## Tested
- All three examples: contact sheets every 0.5 s and half-size video previews (540x960, 30 fps).
- I inspected the sheets, and for reveal and comedy_hold also video frames sampled 4 per second. Frame-difference checks on all three videos showed their largest change at the one planned cut (comedy_hold, 6.0 s). I did not watch real-time playback: please do.
- No camera warnings on the three examples. A deliberately bad camera produced all of: caption band, safe area, behind camera, too near a wall. The render still completed. The "object hides a head" warning was not triggered in any test.
- Examples build from inside camera/examples/; the existing walker template still builds and renders with the module present in a scratch copy.
- The patch applies cleanly to an untouched copy. Your uploaded zip is unchanged, and matches the installed skill.

## Not tested
- Full-size film render, narration, captions.
- A real graphics card, Windows or macOS (rendering here was software, on Linux).
- Whether Claude Code picks up the new pointer and follows it in a fresh session.
- Cars with the helpers, partial arcs, high or low angles, Kick and rumble.

## Still unsupported
Side and back views, over-the-shoulder, true orbits, locking character facing, automatic collision detection, built-in tracking or splines, blur effects (excluded by style).

## Limits of the helpers
- Checks see only listed boxes and listed heads; not hands, feet, props or characters blocking each other.
- Head height comes from the first pose.
- feet() and head() do not work for characters seated in cars.
- Warnings appear only when a shot is built; reused shots are not rechecked.
- The warning text contains "not an error" because short.py only passes on lines containing "error". This avoids changing the script.

## Things to judge in review
- Reveal: after the pull back, Ivy's head is small (about the 15 % lower limit) until the final push in. The pigeons peck but do not react.
- Comedy hold: the two-shot heads are also small; a dark tree clump sits in the top right corner. Gus is half in frame for a moment as the camera slides.
- Comedy hold keeps the silent hold under 1 second, following reference/story.md.
