# Camera quality control

Commands are in `../SKILL.md`. This says what to look for.

## Order

1. Add `rig::check` to every take, after the actors and `w->camera`.
2. `stills` at the start, middle and end of every move.
3. `sheet --every 0.5`, then `--every 0.1` around anything doubtful.
4. `preview`, and watch it. Stills do not show jerks or bad timing.

## The check only warns

Lines start with `camera check (warning, not an error)` and never stop a render. The word "error" is in them because `short.py` passes on only such lines. Fix each one or tell the maker why it stays.

It reports: head outside the safe area, head in the caption band (62 to 78 % of the height), head behind the camera, camera inside or near a listed box, a listed box hiding a head.

It does not see: anything you did not list, hands, feet, props, other people in the way, crouches and jumps (head height comes from the first pose). It samples every 0.1 s. It runs when a shot is built, so shots that `film` reuses from last time are not checked again.

List boxes for what stands near the path, with coordinates from `../reference/directing.md`. Give a second subject `from =` the moment it should be in the picture.

## Look for

- Face clear and readable at every beat, not only at the ends of moves.
- Nothing through a head: poles, trees, frame edges.
- The camera has arrived before the reaction.
- No move that the story does not ask for.
- The last face is held long enough to laugh.

Report only what you rendered and looked at.
