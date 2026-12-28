# Camera archive audit, v1 and v2

Date: 2026-12-27 (Manila). Read-only: no v1 or v2 file, original project file or engine file was changed. No v3 was created.

**Scope limit.** `CARTOON_SHORTS_CAMERA_DELIVERY_v1-v2.zip` was not received. This audit covers the copies in my workspace (`cartoon-shorts-camera-archive/` and the ZIPs built from it). Nothing here verifies your consolidated file.

Labels: **Confirmed** = checked in this audit. **By reading** = from source, not run. **Not verified** = neither.

## 1. Archive integrity (confirmed)
- All 8 ZIPs pass `unzip -t`: both module ZIPs, the two archive ZIPs and the four parts.
- All six videos decode without errors.
- Each patch applies to a clean copy of the original skill.
- Each separate report and patch is identical to the copy inside its module ZIP.
- `CAMERA_CHANGES_v1-to-v2.diff` matches a freshly generated diff.
- `MANIFEST.md` regenerates identically from the files.
- Original skill ZIP hash is unchanged, and the installed skill matches it.

## 2. File inventory

| File (under `cartoon-shorts-camera-archive/`) | sha256, first 16 |
|---|---|
| `MANIFEST.md` | `123ed252df277df8` |
| `VERSION_HISTORY.md` | `b82c77cd5c2c9595` |
| `v1/CAMERA_MODULE_v1.zip` | `e0ec912c7b6319eb` |
| `v1/CAMERA_PATCH_v1.patch` | `fb1ed9cbac6e991b` |
| `v1/CAMERA_REPORT_v1.md` | `30186ff3143ca614` |
| `v1/COMEDY_v1.mp4` | `c174a48f92475502` |
| `v1/REVEAL_v1.mp4` | `44049d7ffc0712e0` |
| `v1/WALKING_v1.mp4` | `e0ccf293ef9592cf` |
| `v2/CAMERA_CHANGES_v1-to-v2.diff` | `0b9f15e80e0fc613` |
| `v2/CAMERA_MODULE_v2.zip` | `2b075f97bd580e32` |
| `v2/CAMERA_PATCH_v2.patch` | `1dc573622f5043d4` |
| `v2/CAMERA_REPORT_v2.md` | `c17683bf5c10f4d5` |
| `v2/COMEDY_v2.mp4` | `316d0df40ef19036` |
| `v2/REVEAL_v2.mp4` | `ac24cfef76642b35` |
| `v2/WALKING_v2.mp4` | `e0ccf293ef9592cf` |

Module contents, both versions: `REPORT.md`, `SKILL_integration.patch`, `camera/CAMERA.md`, `camera/planning.md`, `camera/techniques.md`, `camera/quality.md`, `camera/engine_roadmap.md`, `camera/camera_rig.h`, `camera/examples/{walk_one_take,reveal,comedy_hold}.cpp`. v2 adds `previews/` (3 videos).

## 3. Missing and duplicated files (confirmed)
- **No source, example, document or patch is missing.** Every file the camera documents point to exists in the module or the original skill.
- The module is not standalone: it needs the original skill and engine. The patch points to `camera/CAMERA.md`, so patch and folder must be installed together.
- Intentional duplicates: v2 previews (inside the module ZIP and beside it), reports and patches likewise, and `WALKING_v1.mp4` = `WALKING_v2.mp4`.
- `MANIFEST.md` does not cover the later convenience files: the four parts, `PARTS_NOTE.md`, `CAMERA_MODULE_v2_source_only.zip`, `CAMERA_REVIEW_DOCS_v1-v2.zip` or `READ_ME_FIRST.md`.

## 4. v1 to v2 (confirmed)
| Item | Result |
|---|---|
| `CAMERA.md`, `planning.md`, `engine_roadmap.md`, `walk_one_take.cpp` | unchanged |
| `camera_rig.h` | key type renamed, `glide` validation added |
| `reveal.cpp` | camera end points and field of view, pigeons split into two flocks |
| `comedy_hold.cpp` | actor and camera positions; acting and blink times unchanged |
| `quality.md`, `techniques.md` | new limits |
| Patch | one line: shot list wording |

- **v1 preservation:** module sources come from a surviving v1 copy. The patch is reconstructed, the report restored from printed text and the videos re-rendered. They are faithful rebuilds, **not proven to be the original delivered bytes**. If you kept your first downloads, keep them as originals.
- **v2 preservation:** module ZIP, report, patch and videos are renamed copies of what was delivered.
- Improvements present in v2: patch wording, larger heads (by camera geometry, Ivy 11.8 to 16.2 %, comedy two-shot 14.9 to 18.4 %), dark tree gone, Gus out of the first framing, pigeon take-off, input validation.

## 5. Video comparison (confirmed for my copies)
| Video | Format | Length | Inside v2 ZIP vs separate | Fresh render of v2 source |
|---|---|---|---|---|
| Walking | 540x960, 30 fps, H.264, no audio | 8.0 s, 240 frames | identical | identical |
| Reveal | same | 6.0 s, 180 frames | identical | identical |
| Comedy | same | 7.8 s, 234 frames | identical | identical |

**The hash difference you described does not occur in my copies.** To find where yours differ, compare the full hashes:

    v2 WALKING e0ccf293ef9592cf9899cf4e1983026d70eb565a4f45290af8aa0b85cffb42e8
    v2 REVEAL  ac24cfef76642b35a4d071f8f02feb3cbb374ee0c850b40f4528c62bade9f82d
    v2 COMEDY  316d0df40ef190363bc04f5506997751bf5a2f51cb91fbf04915cf851d3bac40
    v1 REVEAL  44049d7ffc0712e019ffaf272d31f8be86eac653d995ec0bd1ce45ce677f3588
    v1 COMEDY  c174a48f924755028b98856002a305f35bc2a58cea8d717818c859b8cc929ea4

- A preview matching a v1 hash means that ZIP holds v1 videos.
- A preview matching none of these was rendered or re-encoded elsewhere. This includes any walking mismatch, since v1 and v2 walking are the same.
- Better or worse for your files: **not verified**.

**Authoritative v2 previews:** the three with the v2 hashes above.

## 6. Technical findings
Paths are relative to `camera/`. None of these affects the three rendered examples' pictures.

| # | Severity | Finding | Where | Status |
|---|---|---|---|---|
| F1 | Medium | `check` returns 0 warnings for a camera whose position is not a number: a broken camera passes silently. | `camera_rig.h:66-99` | Confirmed |
| F2 | Medium | `step = 0` is accepted and hides problems: the same turned-away camera gave 1 warning by default and 0 with `step = 0`. Negative step or length not tested. | `camera_rig.h:57,72` | Confirmed |
| F3 | Low | `glide` accepts a single key with a not-a-number time, not-a-number positions or query time, and an infinite key time. All return not-a-number. Combined with F1 nothing reports it. | `camera_rig.h:17-24` | Confirmed |
| F4 | Low | Comment says a later crouch **or jump** is not followed. A keyed jump is followed, as `quality.md:26` says. | `camera_rig.h:47` | Confirmed (comment and doc conflict; jump tested during v2) |
| F5 | Medium | "Silent hold under a second": Max stops talking at 2.4 s and reacts at 4.35 s, so 1.95 s has no speech. Only the still camera (3.4 to 4.35 s) is under 1 s. The rule in `reference/story.md:83` concerns silences kept in narration; these examples have none. | `examples/comedy_hold.cpp:2,27-28`; v1 report | Confirmed timing; whether it breaks the rule is a judgement |
| F6 | Low | v2 report says the close-up "has space above the hair". v1 had **more**: about 19 % of the height at 7.0 s against 11 % in v2. v2 is a tighter close-up, not added space. | `CAMERA_REPORT_v2.md`, `examples/comedy_hold.cpp:55` | Confirmed by frames, by eye |
| F7 | Low | Wording says Ivy "jumps". She has a startled face and pop; her position never rises. | `examples/reveal.cpp:20,24`; report, history | By reading |
| F8 | Low | Reveal also animates field of view (68 to 62), which the technique table omits. | `examples/reveal.cpp:38`; `techniques.md:9` | By reading |
| F9 | Note | "Box hides a head" samples 39 points to the head centre only. Thin objects or a partly covered face can be missed. | `camera_rig.h:89-90` | By reading |
| F10 | Note | Every character gets head radius 0.31 unless set. | `camera_rig.h:52` | By reading |

### What holds up
- **Interpolation:** `glide` did not overshoot in any of 6 patterns. By reading, its harmonic-mean tangents (`camera_rig.h:28-32`) keep each segment between its two keys at any spacing. It has no speed limit: up to 1000 m/s in the extreme case. Acceleration jumps at keys are possible.
- **Validation:** empty, equal, reversed and (from the second key) not-a-number times stop with a clear message.
- **`rig::CamKey`:** the v1 clash is real. With both namespaces open, `Key` is ambiguous in v1.
- **Compatibility:** all three v2 examples compile and render with the unchanged engine, with no camera warnings. Compilers print some warnings under `-Wall -Wextra` (13, 5, 8 lines for comedy, reveal, walk); they were not reviewed.
- **Walking:** the standing head position still sits on the face in the `slump` pose (one marked still), so the check of the last beat is reasonable.
- **Pigeons:** the comment about take-off directions (`examples/reveal.cpp:28`) matches `engine/src/kit/city_life.cpp:45-46`.
- **Snippet:** the workaround in `quality.md:32` compiles.

## 7. Unverified claims and untested items
- v1 rebuilt files equal the original delivery.
- The 0.43 m (`duck`) and 0.72 m (`sitFloor`) drops: estimates by eye from one still each, not re-measured.
- "A bad camera raised four kinds of warning" (v1): not re-run.
- Walker template still builds with the module present: not re-run.
- A fresh Claude Code session follows the patch: never tested.
- Full-size render, narration, captions, real graphics card, Windows, macOS.
- Framing with `stunt`, shockwave throws, `sitDown`, `getIn`; cars; partial arcs; high and low angles; `Kick` and `rumble`.
- The "hides a head" warning has never triggered.
- Real-time viewing of the videos. I inspect frames.

## 8. Known bugs and limitations
- Bugs: F1, F2, F3, F4.
- Claims to correct: F5, F6, F7, F8.
- Helper limits: wrong head position for crouching and sitting; no speed limit; checks see only listed heads and boxes, only when a shot is built.
- Engine limits: front-facing flat characters; posed head position not exposed; no collision detection or built-in tracking; pigeons only peck, look or take off.

## 9. Recommended authoritative v2 files
`v2/CAMERA_MODULE_v2.zip`, `v2/CAMERA_REPORT_v2.md` (read with F5 to F7), `v2/CAMERA_PATCH_v2.patch`, `v2/CAMERA_CHANGES_v1-to-v2.diff`, `v2/WALKING_v2.mp4`, `v2/REVEAL_v2.mp4`, `v2/COMEDY_v2.mp4`.

## 10. Readiness for v3
**Ready as a starting point, not yet for installation.** Suggested order, all outside `engine/`:
1. F1 to F3: reject non-finite values and `step <= 0`; make `check` report a non-finite camera.
2. F4, F7, F8: correct the comments and documents.
3. F5: decide whether the 1.95 s without speech is wanted. Changing it changes comic timing, so it is your call.
4. F6: decide which close-up headroom you prefer.
5. Watch the three videos in real time.

Leave v1 and v2 as they are; make corrections in v3, including to claims in the v2 report.
