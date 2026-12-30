# Known limitations

- **Undeclared silences are not caught.** `rig::still` tests only the spans the author lists.
- **It tests the camera only**, not whether the acting reads or the joke lands.
- **Composition is not checked.** The fresh-agent scene has a clipped shop sign and much bare pavement.
- **Hair heights for the headroom check** exist only for Max, Ivy and Gus.
- **Low poses** (`duck`, `sitFloor`) are checked with the standing head position.
- **Listener reveal:** heads are about 22 % of the picture width, and the move lands 0.05 s before the silence.
- **Two examples overlap:** `closeup_headroom` and `comedy_hold` differ mainly in the creep on the final close-up.
- **Older recipes and templates** may still contain camera creeps under wordless reactions. The written guidance now says to leave them out; the recipe code itself was not changed or audited scene by scene.
- **Video playback was not watched by Claude or the test agent.** Frames, pixel differences and camera values were checked. Comic timing needs a human.
- **One fresh-agent run**, made before the final corrections, and the agent could see stored animation preferences. It is an adherence check, not proof of improvement.
- **Engine:** characters are flat and face the camera; no side or back views, orbit or over-the-shoulder shots.
