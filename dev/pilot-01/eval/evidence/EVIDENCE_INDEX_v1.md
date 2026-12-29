# Pilot 01 evidence index (v1)
All links are pinned to commit `d33c57448fde2858c8dc1cacf1e104e29948e1d9`. This index was written after that commit and is not part of it or of `MANIFEST.md`. It describes the evidence and gives no scores or assessment.

**Order for an independent review:** sections 1-3 and the briefs and rubric first. Source code (sections 4-6) and the files in section 7b can show how each video was produced.

## 1. Videos
All are 540x960, 30 fps, H.264, no audio.

| File | Duration (s) | Frames | Link |
|---|---|---|---|
| `t1_reveal.mp4` | 6.2 | 186 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t1_reveal.mp4 |
| `t2_reveal.mp4` | 6.4 | 192 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t2_reveal.mp4 |
| `t3_comedy.mp4` | 9.6 | 288 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t3_comedy.mp4 |
| `t4_comedy.mp4` | 9.4 | 282 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t4_comedy.mp4 |
| `closeup_headroom.mp4` | 7.8 | 234 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/closeup_headroom.mp4 |

`t1`-`t4` were each made from a brief: reveal https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/briefs/reveal.md , comedy https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/briefs/comedy.md . `closeup_headroom` is a separate test example, not made from a brief.
Scoring rubric: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/rubric.md

## 2. Contact sheets
1284x968; 7 columns by 3 rows of 180x320 tiles, read left to right; unused tiles are black. Tile times were found by matching each tile to the closest video frame.

| Sheet | Tiles | Times (s), in tile order | Link |
|---|---|---|---|
| `t1_sheet.jpg` | 12 | 0.233, 0.733, 1.233, 1.733, 2.233, 2.733, 3.233, 3.733, 4.233, 4.700, 5.233, 5.733 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t1_sheet.jpg |
| `t2_sheet.jpg` | 13 | 0.233, 0.733, 1.233, 1.733, 2.233, 2.733, 3.233, 3.733, 4.233, 4.733, 5.233, 5.733, 6.233 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t2_sheet.jpg |
| `t3_sheet.jpg` | 19 | 0.233, 0.733, 1.233, 1.733, 2.233, 2.733, 3.233, 3.733, 4.233, 4.733, 5.233, 5.733, 6.233, 6.733, 7.233, 7.733, 8.233, 8.733, 9.233 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t3_sheet.jpg |
| `t4_sheet.jpg` | 19 | 0.233, 0.700, 1.233, 1.767, 2.233, 2.733, 3.233, 3.733, 4.233, 4.733, 5.233, 5.733, 6.233, 6.733, 7.233, 7.733, 8.233, 8.733, 9.233 | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t4_sheet.jpg |

There is no contact sheet for `closeup_headroom`.

## 3. Close-up still
`headroom_new_7s.png`, 540x960, frame at 7.000 s (frame 210) of `closeup_headroom.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/headroom_new_7s.png

## 4. Source code for each video
| Video | Scene source | Shot lengths |
|---|---|---|
| `t1_reveal` | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t1_reveal.cpp | in the code (no timing file) |
| `t2_reveal` | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t2_reveal.cpp | in the code (no timing file) |
| `t3_comedy` | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t3_comedy.cpp | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t3_comedy_timing.txt |
| `t4_comedy` | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t4_comedy.cpp | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t4_comedy_timing.txt |
| `closeup_headroom` | https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/skill/camera/examples/closeup_headroom.cpp | in the code (no timing file) |

`t4_comedy.cpp` and `closeup_headroom.cpp` include `camera_rig.h`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v2/camera/camera_rig.h
The engine is not in the repository.

## 5. Camera movement, from the code
Positions are (x, y, z) in metres. "fov" is the vertical field of view in degrees. "Move" is a timed change between two set framings. "Creep" is a steady push straight along the view direction.

### t1_reveal (`cameraPath`, one take, aim point in brackets)
| Time (s) | Camera |
|---|---|
| 0-3.65 | from (0.10, 1.45, 3.05) [0.03, 1.32, 0], fov 42; creep 0.06 m/s, about 0.22 m in total |
| 3.65-4.4 | move to (-0.12, 1.50, 4.00) [0, 1.20, -0.20], fov to 62 |
| 4.4-6.2 | creep 0.08 m/s, about 0.14 m |

### t2_reveal (`cameraPath`, one take)
| Time (s) | Camera |
|---|---|
| 0-3.5 | from (0.10, 1.38, 1.65) [0, 1.28, 0], fov 70; creep 0.05 m/s, about 0.18 m |
| 3.5-3.95 | move to (0.02, 1.36, 3.35) [0, 1.14, 0], fov to 72 |
| 3.95-6.4 | no movement |

### t3_comedy (`cameraPath`, one take)
| Time (s) | Camera |
|---|---|
| 0-1.3 | from (-0.40, 1.40, 3.75) [-0.65, 1.20, 7.30], fov 68; creep 0.14 m/s |
| 1.3-2.1 | move to (-0.80, 1.45, 5.45) [-1.33, 1.27, 7.30] (on Max) |
| 2.1-3.2 | creep 0.07 m/s |
| 3.2-3.85 | move to (-0.35, 1.45, 5.75) [0.07, 1.38, 7.30] (on Ivy), fov 67 |
| 3.85-5.55 | creep 0.24 m/s, about 0.41 m |
| 5.55-6.1 | move to (-0.85, 1.45, 5.45) [on Max], fov 68 |
| 6.1-7.4 | creep 0.10 m/s |
| 7.4-8.0 | move to (-0.90, 1.40, 3.85) [on both] |
| 8.0-9.6 | creep 0.08 m/s |

### t4_comedy (custom camera function, smoothed keys, one take, fov 66)
| Time (s) | Camera position | Aim |
|---|---|---|
| 0-3.15 | (-0.66, 1.36, 4.58) to (-0.68, 1.36, 4.68), slow drift | (-0.85, 1.27, 7.75), both |
| 3.15-3.95 | move to (-0.02, 1.44, 6.22) | to (-0.25, 1.42, 7.75), on Ivy |
| 3.95-4.85 | no movement | |
| 4.85-5.5 | move to (-1.28, 1.44, 5.80) | to (-1.45, 1.45, 7.75), on Max |
| 5.5-7.1 | to (-1.38, 1.46, 6.20), slow push | rises to y 1.47 |
| 7.1-7.7 | move to (-0.78, 1.36, 4.62) | to (-0.85, 1.27, 7.75), both |
| 7.7-9.4 | toward (-0.80, 1.36, 4.68), slow drift | |

### closeup_headroom (two shots, one cut at 6.0 s, fov 66)
| Time (s) | Camera position | Aim |
|---|---|---|
| 0-2.2 | (0.55, 1.30, 6.02) to (0.52, 1.30, 6.08) | (0.42, 1.12, 7.80) |
| 2.2-3.4 | move to (-0.20, 1.30, 5.22) | to (-0.20, 1.08, 7.80) |
| 3.4-6.0 | no movement | |
| 6.0 | cut to (0.45, 1.46, 6.25) | (0.30, 1.47, 7.80) |
| 6.0-7.8 | creep 0.08 m/s, about 0.14 m | |

## 6. Character movement that could affect framing
No character walks or changes standing position in any scene. Each actor also has built-in idle motion (`live()`) and blinks. "yaw/pitch/tilt" turn or lean the head or figure; "pop" and "shake" are the engine's jolt and tremble.

| Video | Movements (time in s) |
|---|---|
| `t1_reveal` | Max holds a hand at his ear; yaw/tilt changes 0.75, 1.55, 2.45; head level 4.85; pop 5.7. Gus and Ivy are present from 0 s; Gus tilts 4.95. The phone is a separate still object. |
| `t2_reveal` | Max gestures with one hand and changes yaw 0.55, 1.35, 2.05; tilt/pitch 2.25, 3.15; pop 5.5; tilt 5.56. Gus and Ivy are invisible until 3.5 s; Gus tilts 5.62. The phone is a separate still object. |
| `t3_comedy` | Ivy: hand on hip, tilt 0.7 (pop) and 1.4, arms relax 4.3, one brow 9.0. Max: think pose 0.85, pop 1.75, point 1.85, hand on hip 2.95, yaw 6.55, arms relax 6.62, pop 7.0, shake 7.3, shrug 7.6 and 8.55, shake 9.05, slump 9.15. |
| `t4_comedy` | Ivy: hand on hip, tilt/pop 0.75, arms relax 3.25. Max: think pose 1.33, point with pop 2.27, hands on hips 3.3, arms relax 6.45, pop 7.02, shrug 7.6, arms up with pop 8.3, slump with shake 9.0. |
| `closeup_headroom` | Max: hand on hip from 0, head turns (yaw) 4.5, arms relax 5.1; in the second shot (local time +6.0) head turns back to front 6.7. Gus: still, one blink. |

## 7. Links to the other evidence
### 7a. Visual and source files
Listed above.

### 7b. Read after scoring
- `ANALYSIS.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/ANALYSIS.md
- `IMPROVEMENTS.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/IMPROVEMENTS.md
- `README.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/README.md
- `MANIFEST.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/MANIFEST.md
- `eval/results/RESULTS.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/RESULTS.md
- `eval/results/t2_reveal_shots.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/results/t2_reveal_shots.md
- `eval/evidence/agent_reports.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/evidence/agent_reports.md
- `eval/evidence/prompts.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/evidence/prompts.md
- `eval/evidence/files_read.txt`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/evidence/files_read.txt
- `eval/evidence/boundary_checks.txt`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/evidence/boundary_checks.txt
- `eval/evidence/start_hashes.txt`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/evidence/start_hashes.txt
- `eval/headroom.py`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/eval/headroom.py
- `skill/SKILL.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/skill/SKILL.md
- `skill/camera/PROCEDURE.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/skill/camera/PROCEDURE.md
- `skill/camera/comedy_and_reactions.md`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/dev/pilot-01/skill/camera/comedy_and_reactions.md

### 7c. Earlier module previews at the same commit (not part of Pilot 01)
- `v1/previews/COMEDY_v1.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v1/previews/COMEDY_v1.mp4
- `v1/previews/REVEAL_v1.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v1/previews/REVEAL_v1.mp4
- `v1/previews/WALKING_v1.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v1/previews/WALKING_v1.mp4
- `v2/previews/COMEDY_v2.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v2/previews/COMEDY_v2.mp4
- `v2/previews/REVEAL_v2.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v2/previews/REVEAL_v2.mp4
- `v2/previews/WALKING_v2.mp4`: https://raw.githubusercontent.com/hluii1/cartoon-shorts-camera-development/d33c57448fde2858c8dc1cacf1e104e29948e1d9/v2/previews/WALKING_v2.mp4

## 8. Missing or incomplete evidence
- No contact sheet for `closeup_headroom`.
- Contact sheets sample about every 0.5 s, so shorter events can fall between tiles.
- Previews are half size (540x960). No 1080x1920 render and no audio or narration.
- Only the `t2` shot plan was saved as a file. Plans for `t1`, `t3` and `t4` were not.
- `agent_reports.md` is a condensed record, not the agents' exact replies. Raw transcripts are not available.
- The agents' own stills, render logs and camera-check output were not saved.
- `t3` and `t4` were interrupted by a usage limit and resumed.
- One output per folder; no repeat runs.
- The rubric has not been filled in. There are no independent scores yet.
- No camera-speed or on-screen size measurements for `t1`-`t4`.
- Headroom was measured only on the close-up test; only the 7.0 s frame is saved.
- Section 5 and 6 are read from the code. They are not measured from the video.
