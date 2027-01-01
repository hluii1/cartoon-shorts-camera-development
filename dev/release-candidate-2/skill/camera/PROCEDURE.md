# Camera procedure

Follow these steps in order for every scene. The shot plan comes first: **write `<scene>_shots.md` beside the scene file, holding steps 1 to 7, before any scene code.**

Background, when a step needs it: framing numbers and positions `../reference/directing.md`, moves `techniques.md`, helpers `camera_rig.h`, checks `quality.md`, reveals, reactions and silences `comedy_and_reactions.md`.

## 1. Read the story
Write three sentences: what the person in it wants, what turns it, what the joke or final picture is.

## 2. Beat sheet
One row per thing the audience must notice, in order.

| Beat | Seconds | Words heard | Feeling | Subject | Must be visible | Must still be hidden |
|---|---|---|---|---|---|---|

"Must still be hidden" is what protects a reveal. A row with nothing to see is dead time.

## 3. Silences
List every intended silent reaction as a span: `Silence: 2.4 to 6.7`. It starts when the last word ends; with no preceding dialogue, it starts when the intended reaction starts. It ends at the next spoken word or its caption, whichever comes first, or else with the scene. Inside the span the camera does not change at all: no move, creep, push, pan, zoom, roll, reframing or cut. So every reframing lands before the span starts, and one framing has to hold everything the silence needs.

## 4. Takes and cuts
Put beats into continuous takes. For each cut write its reason: new place, jump in time, a reveal a move would give away, or comic timing. No reason: reframe instead. No cut inside a silence; a cut may fall on the word that ends it.

## 5. Framing, per beat
- Shot size from the distance table in `directing.md`: wide to say where, medium for talk and hands, close for a face that changes the story.
- Say which side of the picture each person is on. Keep it through cuts.
- **Reaction close-up:** gap above the hair 19 % of the picture height (17 to 21 accepted), head about 40 to 55 % of the picture width, face above the caption band.
  For close-ups this replaces the aim height of `directing.md` (1.2 to 1.35 m), which leaves too little headroom: aim where the gap needs it.
  With a level camera: `gap = 0.5 - (headMiddle + hair - aimHeight) / (2 * tan(fov / 2) * distance)`, so
  `aimHeight = headMiddle + hair - (0.5 - 0.19) * 2 * tan(fov / 2) * distance`. Hair above the head middle: `rig::hairAbove` (max, ivy, gus). Anybody else: measure on a still.

## 6. Movement, per beat
Choose one and give its purpose in a few words.

| Purpose | Move |
|---|---|
| let a silent reaction land | hold, completely still (required) |
| keep a talking picture alive | small creep, only while words are heard |
| "look closer at this" | push in, finished before any silence |
| "now see where we are / who else is here" | pull back, or rise |
| stay with someone going somewhere | follow |

No purpose: hold. Give each move a start, an end and a length, and let it rest before the thing it shows.

## 7. Timing, reveals and reactions
- With narration: take the times from `voice.wav` and put each beat on its word.
- Without: give every beat time to be read. A new picture needs about a second before it can change again.
- For each reveal: what hides it before, the moment it appears, how long it stays readable. See `comedy_and_reactions.md`.

## 8. Code
- `glide` for camera position and aim, `feet` and `head` for targets.
- In each shot function: `rig::check` with every face that matters and every solid thing near the camera; for a reaction close-up also `rig::closeup`.
- In `RK_SCENE`, on the finished film: `rig::still(f, {{from, to}, ...})` with **every** silence of the shot plan, in film seconds.

    RK_SCENE(my_film) {
      Film f = joinShots({{"take", 6.7, takeShot}, {"face", 1.1, faceShot}});
      rig::still(f, {{2.4, 6.7}});
      return f;
    }

## 9. Verify, in this order
1. Stills at: the first frame, just before and just after every reveal, start, middle and end of every silence, every close-up, the last frame. A shot's own checks run only when that shot is drawn.
2. Read every `check` line. Any `FAIL` or `outside` must be fixed. Other warnings: fix, or say why they stay. No warnings does not mean the picture is good.
3. Contact sheet (`sheet`): order, jumps, dead stretches. Then `--every 0.1` around reveals.
4. Preview, and watch the video if you can; if you cannot, say so.
5. Report what you rendered and looked at, what is still wrong, and what the engine cannot do.

## Say no plainly
Characters are flat and face the camera. There is no side or back view, orbit or over-the-shoulder shot. If asked for one, say so and offer the closest thing that works (a two-shot from the front, a cut to a reverse framing that keeps each person's side).
