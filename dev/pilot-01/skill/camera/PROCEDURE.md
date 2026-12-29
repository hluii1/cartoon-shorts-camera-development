# Camera procedure

Follow these steps in order for every scene, before writing code. Write the outputs down (a `<scene>_shots.md` beside the scene file) so they can be reviewed.

Background, when a step needs it: framing numbers and positions `../reference/directing.md` (the only source for numbers), moves `techniques.md`, helpers `camera_rig.h`, checks `quality.md`, reveals, reactions and silences `comedy_and_reactions.md`.

## 1. Read the story
Write three sentences: what the person in it wants, what turns it, what the joke or final picture is.

## 2. Beat sheet
One row per thing the audience must notice, in order.

| Beat | Words heard | Feeling | Subject | Must be visible | Must still be hidden |
|---|---|---|---|---|---|

"Must still be hidden" is what protects a reveal. A row with nothing to see is dead time.

## 3. Takes and cuts
Put beats into continuous takes. For each cut write its reason: new place, jump in time, a reveal a move would give away, or comic timing. No reason: reframe instead.

## 4. Framing, per beat
- Shot size from the distance table in `directing.md`: wide to say where, medium for talk and hands, close for a face that changes the story.
- Say which side of the picture each person is on. Keep it through cuts.
- Headroom for a reaction close-up: aim for a gap above the hair of about 19 % of the picture height (initial target, under review by the owner). Start from the calculation, then measure on a still; hair differs by person.
  Picture height at distance d is `2 * tan(fov / 2) * d`. With a level camera the gap is `0.5 - (hairTop - cameraHeight) / height`.
- The face stays above the caption band.

## 5. Movement, per beat
Choose one and give its purpose in a few words.

| Purpose | Move |
|---|---|
| let a performance or a joke land | hold, completely still |
| keep a talking picture alive | small creep |
| "look closer at this" | push in |
| "now see where we are / who else is here" | pull back, or rise |
| stay with someone going somewhere | follow |

No purpose: hold. Give each move a start, an end and a length, and let it rest before the thing it shows.

## 6. Timing
- With narration: take the times from `voice.wav` and put each beat on its word.
- Without: give every beat time to be read. A new picture needs about a second before it can change again.
- Mark the silences. See `comedy_and_reactions.md`.

## 7. Reveals and reactions
Mark for each: what hides it before, the moment it appears, how long it stays readable. Then check the frame just before the moment: nothing of the surprise may show.

## 8. Code
`glide` for camera position and aim, `feet` and `head` for targets, `check()` with every face that matters (limit `from`/`to` to when it matters) and every solid thing near the camera.

## 9. Verify
1. No unexplained `camera check` warnings. No warnings does not mean the picture is good: the check only warns, tests one point per face for hiding, and does not follow a crouch or sit.
2. Stills at: the first frame, just before and just after every reveal, the middle of every hold, the last frame. Look at each.
3. Contact sheet: order, jumps, dead stretches.
4. List the defects, fix the worst, render the same seconds again.
5. Report what is still wrong and what the engine cannot do.

## Say no plainly
Characters are flat and face the camera. There is no side or back view, orbit or over-the-shoulder shot. If asked for one, say so and offer the closest thing that works (a two-shot from the front, a cut to a reverse framing that keeps each person's side).
