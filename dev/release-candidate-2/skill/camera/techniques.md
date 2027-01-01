# Camera techniques

"Tested" means rendered as stills and video from the example named. Anything else needs stills first.

| Move | How | Where | Status |
|---|---|---|---|
| Follow a walker | `c.pos = rig::feet(a,t) + glide(offsets)`, then `lookAt` | `examples/walk_one_take.cpp` | tested |
| Push in while following | shrink the offset over time | same | tested |
| Pull back and rise | two `glide` paths, position and aim | `examples/reveal.cpp` | tested |
| Change of field of view (zoom) | set `c.fov` every frame from `glide` or `lerp`; never in a silence | `examples/reveal.cpp` (68 to 62) | tested |
| Listener reveal | pull back, people switched on while out of frame | `examples/listener_reveal.cpp` | tested |
| Reframe one to two people | `glide` position and aim to the midpoint | `examples/comedy_hold.cpp` | tested |
| Dead hold | repeat the same value in two keys | same | tested |
| Motivated cut | second entry in `joinShots` | same | tested |
| Simple authored path | `cameraPath()` | `../cookbook/camera_moves.cpp` | existing |
| Shake after an impact | `Kick`, `rumble` (`kit/blast.h`) | `../cookbook/shockwave.cpp` | existing |
| Cars and drivers | custom camera in car space | `../templates/driver.cpp`, `../films/demo.cpp` | existing |
| Partial arc | `glide` with a middle position | none | untested |

"Existing" examples ship with the project and were not rendered again for this module.

## The helpers, `camera_rig.h`

Copy it beside the scene file and `#include "camera_rig.h"`. The examples also find it one folder up.

- `rig::glide(keys, t)`: smooth through `{time, vec3}` keys, never overshoots, rests where two values are equal.
  - At least one key, times strictly increasing. Otherwise the render stops with a `camera_rig error` line naming the key.
  - It does **not** limit speed. Keys close in time and far apart, or quick back-and-forth, give a whip or a jerk. Space them out and watch the preview.
- `rig::feet(actor, t)`: where the actor stands, evened out. For following.
- `rig::head(actor, t)`: middle of the head for a standing figure. Wrong for crouching or sitting: see `quality.md`.
- `rig::check(world, seconds, {...}, name)`: warnings about framing, caption band, listed obstacles and unusable numbers.
- `rig::still(film, {{from, to}})`: in `RK_SCENE`; reports PASS or FAIL for each silence (position, aim, roll, field of view, cuts).
- `rig::closeup(world, from, to, head, hair, name)`: the gap above the hair on every frame. `rig::hairAbove(name)` for max, ivy, gus.

`feet` and `head` work for actors added to the world, not for somebody sitting in a car.

## Traps

- `cameraPath`: a stop without `move` is a hard cut.
- `cameraPath`: angles are blended between stops, so a moving aim drifts off the subject. To stay on somebody, call `lookAt` every frame.
- Field of view defaults to 75. Set it.
- Never keep state between frames. Everything comes from `t`.
- The camera goes through walls. Nothing stops it.
- Following far: move `nearShadow` along in a `tick`.
- `track()` in other scenes is local to those files. Use `glide`.
