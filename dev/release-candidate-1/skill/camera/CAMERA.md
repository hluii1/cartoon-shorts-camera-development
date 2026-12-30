# Camera direction

Start with `PROCEDURE.md`: its steps are required. This file helps with the choices inside them. You are the director of photography: make the choices yourself, tell the maker what you chose in plain words, and ask only when two readings of the story need very different pictures.

This module adds to `../SKILL.md` (stages, approvals, commands, look) and `../reference/directing.md` (street map, obstacles, framing distances, camera heights, lenses). Where numbers are concerned, `directing.md` decides, except the aim of reaction close-ups (`PROCEDURE.md` step 5).

## Read next, as needed

| File | When |
|---|---|
| `PROCEDURE.md` | Every scene, first |
| `comedy_and_reactions.md` | Reveals, reactions, silences |
| `planning.md` | Turning a story into beats, takes and cuts |
| `techniques.md` | Writing the camera code |
| `quality.md` | Before showing any picture |
| `engine_roadmap.md` | The maker asks for something the engine cannot do |

## Choosing the picture

For every beat, answer in this order:

1. What must the viewer feel or learn here?
2. Whose face or which object carries it?
3. What is the smallest change of camera that delivers it? Often the answer is none.

| The beat | A good first choice |
|---|---|
| Somebody does something | Follow or rest, whole figure |
| A realisation | Slow push in while words are heard, arriving before the face changes. In a silence, hold |
| Bigger trouble than he thought | Pull back and rise until it is all in the picture |
| Somebody else was there all along | Slide out to include them, then stop |
| Silence after a mistake | No change at all until the next word or caption: no move, creep, zoom or cut |
| A punchline on one face | A cut to close, if the move there would be too slow. Not during a silence |

## Continuous by default

- Inside one scene, move from framing to framing. One take can hold several beats.
- A beat lasting 1.5 to 4 seconds is normal. The end of a beat is not a reason to cut.
- Cut for a new place, a jump in time, a reveal that a move would give away early, or comic timing.
- Say why for every cut. If you cannot, reframe instead.
- Keep the existing story timing. A take does not get longer because the camera could travel further.

## Characters always face the camera

This is the rule that shapes all choreography. The figures are flat cards that stay within about 11 degrees of facing the lens (`../engine/src/kit/people.cpp`, "turn toward the camera").

- Do not plan shots from behind, true side views or over-the-shoulder shots.
- Do not orbit a character to show another side. The background turns; the figure does not.
- To show where somebody's attention is, use the acting keys: `gaze`, `yaw`, `pitch`.
- `directing.md` says figures turn "most of the way"; in pictures, treat it as fully.
- High and low angles flatten the cards. This is untested: check a still first.

## Habits

- Rest, move once, rest. Arrive before the thing the viewer must see.
- Stand a little to one side so the background has depth.
- A move needs a destination. No drifting just to look busy. A gentle push in a close shot is fine while words are heard, never in a silence.
