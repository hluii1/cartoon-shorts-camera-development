# Planning takes, beats and cuts

## The beat sheet

This is the shot list of `../SKILL.md` stage 3, with beats grouped into takes. Write it before code.

| Take | Seconds | Beat | What we see | Camera | Ends with |
|---|---|---|---|---|---|
| 1 | 0.0 to 4.0 | stroll | Max, whole figure | backs ahead of him, closes in as he slows, lands by 4.0 | his stop |
| 1 | 4.0 to 5.2 | notices (no words from here) | eyes up | completely still | the gasp |
| 1 | 5.2 to 8.0 | deflates | face and slump | completely still | hold |

The last column is "cut: reason" whenever a take ends before the scene does.

## One take in code

- One take = one shot function = one world, with all actors in it from the start.
- A cut = a second entry in `joinShots`, and that is a new world. It cannot move continuously into the next.
- Put the acting keys first. Then time the camera to the acting, not the other way round.
- `<scene>_timing.txt` can shorten a take, which cuts off its end. Check the last beat after any change.

## Continuity

- Keep left and right: somebody walking to the right stays walking to the right after a cut.
- Two people: stay on the same side of the line between them (`../reference/directing.md`).
- After a cut, change the size of the picture clearly or the direction by more than 30 degrees.
- A new framing inside a take needs no such jump.

## Reveals

- Decide what is hidden by the first framing: outside the edge, or too close to the face to see.
- Build it before the camera looks. Build everything the path will see, including the start of the move.
- One move, then rest, then the reaction: eyes first.
- Hiding and readability: `comedy_and_reactions.md`.

## Comedy

- Stop the camera completely for the whole silence, until the next word or caption. A creep softens the joke. See `comedy_and_reactions.md`.
- A silent reaction has no fixed maximum length. With narration, keep the beat with `--keep`.
- Intentional holds look alike on a contact sheet. That is fine; anything else that looks alike is dead time.
