# Known limitations

- **Undeclared silences are not caught.** `rig::still` tests only the spans the author lists.
- **It tests the camera only**, not whether the acting reads or the joke lands.
- **Composition is not checked.** The fresh-agent scene has a clipped shop sign and much bare pavement.
- **Hair heights for the headroom check** exist only for Max, Ivy and Gus.
- **Low poses** (`duck`, `sitFloor`) are checked with the standing head position.
- **Listener reveal:** heads are about 22 % of the picture width, and the move lands 0.05 s before the silence.
- **Two examples overlap:** `closeup_headroom` and `comedy_hold` differ mainly in the creep on the final close-up.
- **Older recipes and templates** may still contain camera creeps under wordless reactions. The written guidance now says to leave them out; the recipe code itself was not changed or audited scene by scene.
- **Manual playback review covers videos 1 to 5 only.** Video 6 (the fresh-agent scene) has not been manually reviewed. Claude and the test agent did not watch playback; they checked frames and numbers.
- **Reveal opening:** some pigeons show at the bottom edge from the first frame, which weakens the surprise (also in RC1 and v2).
- **Reveal ending:** the camera no longer moves back in, so Ivy's face stays smaller than in RC1.
- **Smoothed camera paths:** changing the ending of the two corrected examples also changed their movement slightly before the silence.
- **Open review notes, not blockers:** see [REVIEW.md](REVIEW.md).
- **One fresh-agent run**, made before the final corrections, and the agent could see stored animation preferences. It is an adherence check, not proof of improvement.
- **Engine:** characters are flat and face the camera; no side or back views, orbit or over-the-shoulder shots.
