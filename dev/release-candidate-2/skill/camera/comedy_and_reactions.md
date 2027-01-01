# Reveals, reactions and silences

## Reveals
- Hide by framing: too tight, aimed elsewhere, or not yet in the move. A head or shoulder at the edge gives it away.
- When framing alone is risky, also keep the hidden people switched off (`node->visible` in a `lateTick`). Switch them on while they are still outside the picture, never in view. See `examples/listener_reveal.cpp`.
- Set the framing before the reveal so the surprise has a clear place to appear. One move or one cut.
- Land the move before the reaction, and hold at least a second.
- Readability: after the reveal, check the reacting face at phone size. If eyes cannot be read (head under about a quarter of the picture width), place people closer together, frame tighter, or give the reaction its own close-up before the silence starts or after it ends.
- Look at every 0.1 s just before the reveal: nothing of the surprise may show.

## Reactions
- Order: the thing happens, a short delay, eyes, head, face. Timing frame by frame: `../reference/directing.md`.
- The camera arrives before the reaction starts and does not move while the face changes.
- One face at a time. The other person holds still.

## Silences
- A silence is a beat with its own picture: setup, stop, wait, reaction.
- It starts when the last word ends; with no preceding dialogue, when the intended reaction starts.
- From its start to the next word or caption (or the end of the scene) the camera is **completely** still: one framing, no creep, no push, no zoom, no cut. Declare it to `rig::still`.
- There is no fixed maximum length (owner's decision, 2026-12-28). Never shorten it to fit a guideline.
- The character carries it: a blink, eyes moving, one slow head turn.
- Test it: play the preview. If you stop wondering what happens next, it is too long.
- With narration, keep the pause in the voice with `--keep`.
