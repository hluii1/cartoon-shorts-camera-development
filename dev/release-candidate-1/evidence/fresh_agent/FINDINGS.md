# Fresh-agent comedy test (single run, not a comparison)

Brief given: about 9 s, no voice or sound. Ivy asks Max to guess her age; he guesses with confidence; she just looks at him; he tries to take it back; the silence is the joke. The brief contained no camera requirements.

| Instruction | Followed? | Evidence |
|---|---|---|
| Shot plan before code | yes | file times; `guess_age_shots.md` |
| Silences listed and declared to `rig::still` | yes | 2.75 to 6.3 s, 8.1 to 9.2 s |
| Camera motionless in both | yes | `stillness_pixels.txt` (independent pixel check) |
| Move finished before the silence | yes | camera keys end at 2.5 s |
| Cuts only where a silence ends | yes | 6.3 s (next caption), 8.1 s (end of last caption) |
| Close-up headroom | yes | 18.0 to 19.5 % |
| Watched the video | no | reported by the agent |

Deviation: the plan says the first push ends at 2.4 s; the code ends it at 2.5 s.

**Limits:** the agent ran before the final documentation corrections. Its context included the owner's stored animation preferences, including continuous camera movement, so this was not a clean-room test.
