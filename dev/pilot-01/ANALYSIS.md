# Pilot analysis (added after RESULTS.md, which is kept as written)
Judgements here come from contact sheets, scene code and agent reports. The rubric has not been scored.

## Why the module did not demonstrate an improvement
These are likely reasons, not proven ones.
- **Baseline not clean.** t3 and t4 reported using a saved preference for continuous camera work. t1 and t2 were started the same way, so probably had it too. It can push both versions toward the same single take.
- **Both versions converged.** Each reveal is one take with a pull back; each comedy scene is one moving take.
- **Instructions were advice only.** Nothing stops an agent from coding before the plan exists, and some steps were skipped.
- **Instructions pull against each other.** `PROCEDURE.md` step 3 says keep moving within a scene; the silence section says stop the camera. `planning.md` still says holds stay under a second.
- **The test was small.** One run per arm, simple briefs, no scoring. A modest difference could not show.
- **My test prompt** forbade `sheet`, so `PROCEDURE.md` step 9.3 (contact sheet) could not be followed by anyone.

## Instructions the module agents did not follow
| Instruction | t2 (reveal) | t4 (comedy) |
|---|---|---|
| `PROCEDURE.md` intro: write the plan before code | Wrote it afterwards | No shot file |
| Step 2: beat sheet with words, feeling, subject, visible, hidden | Partial table | Table in the report only |
| Step 8: `glide`, `head`, `check()` | None used | Used |
| Silences: stop the camera completely | Not applicable | Still only 3.95-4.85 s of the silence; moves 4.85-5.5, pushes 5.5-7.1, pulls back 7.1-7.7 |
| Reactions: camera does not move while the face changes | Followed (still from 3.95 s) | Max's face changes at 5.55, 6.1 and 7.02 s during the push |
| Step 9.3: contact sheet | Forbidden by my prompt | Forbidden by my prompt |

## Why the original's comedy framing read better
This is about Ivy's close-up only, not the whole scene. Sizes are calculated from the camera code (head 0.6 m wide, `directing.md` formula).

| | t3 (original) | t4 (module) |
|---|---|---|
| Camera to Ivy | about 1.6 m, pushing to about 1.2 m | about 1.5 m, held |
| Ivy's head, share of picture width | about 50 %, growing to about 67 % | about 53 % |

The larger head makes the flat stare easier to read. It comes from the push (`t3_comedy.cpp`, third camera stop, `.creep = 0.24`), which also means t3 never holds still there. t4 is steadier but smaller. Why t4 chose the smaller framing is not known.

## What caused the shorter comedy silence
It was barely shorter, and no cause can be pinned on the module.

| Measure | t3 (original) | t4 (module) |
|---|---|---|
| Max stops talking to next talk | 2.85 to 7.6 = 4.75 s | 3.0 to 7.55 = 4.55 s |
| Gap with no captions | 3.1 to 7.6 = 4.50 s | 3.15 to 7.55 = 4.40 s |
| Scene length | 9.6 s | 9.4 s |

The difference is each agent's own key timing, inside a brief that said "about 9 seconds". The earlier remark "holds only briefly, then moves" was about the camera standing still, not the length of the silence. Neither is the 1.95 s hold of `comedy_hold.cpp`, which is a different scene and was not changed.

## Keeping saved preferences out of the next baseline
1. Before the run, the owner turns off "Generate memory from chats" in Settings. The assistant cannot do this.
2. Each fresh agent is first asked to list every saved user preference it can see. Its answer is stored as evidence.
3. If any agent sees one, the run does not count. Telling agents to ignore preferences is not enough.
4. Both arms get the same prompt, and `sheet` is allowed.
5. At least three runs per arm; videos are renamed at random before scoring.
