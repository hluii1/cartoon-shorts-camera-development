# Camera module: revision 2 (proposal, not installed)

Nothing was installed into the original project and the engine was not changed.

## What changed since revision 1

| Your point | Change |
|---|---|
| 1. Patch wording | Now reads "One line per story beat, with beats grouped into continuous takes." 1.5 to 4 s is stated as a guideline for beats, not a reason to cut. |
| 2. Reveal | Same choreography (hold, pull back and rise, hold, push in). The pull back ends nearer and narrower: Ivy's head goes from about 12 % to 16 % of picture height (from camera geometry, hair not counted). Tighter ring of birds. |
| 2. Pigeon reaction | Three of ten take off when she jumps (4.45 s) and leave to the sides. The engine offers only pecking, looking about and startled take-off. They cannot look at her or approach her. |
| 3. Comedy hold | Head in the two-shot from about 15 % to 19 %. Actors closer and the stage moved, so the dark tree is gone. Gus is fully out of the first framing. Close-up has space above the hair. Acting times, the 2.2 to 3.4 s camera slide and the cut at 6.0 s are unchanged. |
| 4. camera_rig.h | `glide` now refuses bad input with a clear message. Its key type is renamed `rig::CamKey`, because `rig::Key` clashed with the engine's `rk::Key` when both namespaces were opened. |
| 5. Walking one-take | Scene unchanged. Its video is in `previews/`. |

## Robustness tests

| Case | Result |
|---|---|
| No keys | Stops with `camera_rig error: glide() was given no keys` |
| One key | Constant value |
| Equal, reversed or not-a-number times | Stops with an error naming the key. Through `short.py` the message is shown and the render does not happen. |
| Time outside the keys | Holds the first or last value |
| Repeated positions | Rests, no overshoot |
| Zigzags, sudden slow to fast, keys 0.001 s apart | No overshoot, but **no speed limit**: up to 1000 m/s in the extreme test. It will whip or jerk. Not handled, documented. |
| Jump keyed as a higher `.at` | Head position matches the still; check warns correctly |
| `duck`, `sitFloor` | **Not handled.** `rig::head` stays at standing height (about 0.43 m too high for Max ducking, 0.72 m sitting), so the check can raise the wrong warning or miss a real one. |
| `stunt`, shockwave throws, `sitDown`, `getIn` | Not tested. Do not trust the check. |

The engine does not expose the posed head position, so the fix for low poses is manual: give the subject its own head function with a measured drop (example in `camera/quality.md`). A real fix needs a small engine change, which I have not made.

Unlike the framing checks, which only warn, bad `glide` input stops the render. There is no sensible picture to draw from it. Say if you want a warning and a fallback instead.

## Tested
- All three examples rendered as half-size previews (540x960, 30 fps) with the revised header, with no camera warnings.
- Stills and sampled video frames inspected. The only hard jump in any video is the planned cut in comedy_hold.
- I have not watched the videos in real time. Please do.

## Not tested
- Full-size render, narration, captions, a real graphics card, Windows or macOS.
- Whether a fresh Claude Code session picks up the pointer and follows it.
- Cars with the helpers, partial arcs, high or low angles, Kick and rumble.
- The "object hides a head" warning has never triggered in a test.

## Still unsupported
Side and back views, over-the-shoulder, true orbits, locking character facing, automatic collision detection, built-in tracking or splines, blur effects.

## To judge
- Gus is still cut by the frame edge for under a second while the camera slides. That is how the slide reveals him.
- The two-shot is limited by the narrow vertical frame: bigger heads would need the two characters overlapping or a cut.
- In the reveal, the departing birds are only briefly in view.
