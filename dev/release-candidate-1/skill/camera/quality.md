# Camera quality control

Commands are in `../SKILL.md`. This says what to look for.

## Order

1. Add `rig::check` to every take, after the actors and `w->camera`; `rig::closeup` to reaction close-ups; `rig::still` with every silence in `RK_SCENE`.
2. `stills` at the start, middle and end of every move and every silence, and of every close-up.
3. `sheet --every 0.5`, then `--every 0.1` around anything doubtful.
4. `preview`, and watch it. Stills do not show jerks or bad timing. If you cannot watch video, say so in the report.

## The checks only warn

`rig::still` and `rig::closeup` also only warn, and also print their PASS lines. A `FAIL` or `outside` line must be fixed before the scene is shown.

Lines start with `camera check (warning, not an error)` and never stop a render. The word "error" is in them because `short.py` passes on only such lines. Fix each one or tell the maker why it stays.

It reports: head outside the safe area, head in the caption band (62 to 78 % of the height), head behind the camera, camera inside or near a listed box, a listed box hiding a head.

It does not see: anything you did not list, hands, feet, props or other people in the way. It samples every 0.1 s. It runs when a shot is built, so shots that `film` reuses from last time are not checked again.

## Crouching, sitting and jumping

`rig::head` is where the figure is keyed to stand, plus the head height of the first keyed pose.

| Action | Followed? |
|---|---|
| A jump keyed as a higher `.at` | yes: the position follows the keys (checked against a still) |
| `duck`, `sitFloor` and other low poses | **no**: the check uses the standing head and gives wrong answers, both false alarms and silence |
| `stunt`, shockwave throws, `sitDown` / `getIn` | not tested: do not trust the check |

For a low pose, give the subject its own head function, with the drop measured from a still:

    {"max", [=](double t) { return rig::head(*max, t) + vec3{0, t > 2.6 ? -0.72 : 0.0, 0}; }}

0.72 m was Max in `sitFloor`; `duck` was about 0.43 m down and 0.2 m to the side. Other characters and poses differ. If the first keyed pose is a low one, every later head height is wrong too.

List boxes for what stands near the path, with coordinates from `../reference/directing.md`. Give a second subject `from =` the moment it should be in the picture.

## Look for

- Face clear and readable at every beat, not only at the ends of moves.
- Nothing through a head: poles, trees, frame edges.
- The camera has arrived before the reaction, and nothing about it changes during a silence.
- Close-ups: 17 to 21 % above the hair, nothing cut off.
- No move that the story does not ask for.
- The last face is held long enough to laugh.

Report only what you rendered and looked at.
