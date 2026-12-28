# Camera archive verification, v1 and v2 (report revision r1)

Date: 2026-12-28 (Manila). Checked from a fresh clone at commit `07059c4c335c2ead5295f7b42e26b154526680e5`. Verification changed nothing in the repository. This report was added afterwards as one new file.

## Summary
- All files expected for v1 and v2 are present. Manifest paths, sizes and SHA-256 hashes all match.
- The reported audit filename discrepancy **was not reproduced**.
- Findings F1 to F10 **still hold**. None is fixed. F2 now also covers a negative step.
- Some claims in the v2 report and `VERSION_HISTORY.md` are inaccurate (section 9).

## 1. Repository identity
`hluii1/cartoon-shorts-camera-development`, public, branch `main` (the only branch). Two commits before this report: `f64bfd9` (initial README) and `07059c4` (archive upload).

## 2. File inventory at 07059c4: 33 files
| File | Bytes | SHA-256 |
|---|---|---|
| `AUDITS/CAMERA_ARCHIVE_AUDIT_v1-v2_1.md` | 10329 | `d1556239da10e4d129059c7da9085252db8a0109b01ccb7a96ff852a5c3e260d` |
| `MANIFEST.md` | 8660 | `47fdc280dfc70d71d5cd3d488d6dc16c7be4f884ff6d259a8b1c3a7a32251bb1` |
| `README.md` | 1531 | `53817c28cab67ec85191dd86545b90512e6049e18d5f55a47bb7fdc601fa652b` |
| `VERSION_HISTORY.md` | 3164 | `b82c77cd5c2c959554f5512cc6ed4f672296ba22bca979d686dc2bc60523faa6` |
| `v1/CAMERA_PATCH_v1.patch` | 4061 | `fb1ed9cbac6e991bad7989c59b2b57c09130e84e0840a1fe70e8b9da89097d8e` |
| `v1/CAMERA_REPORT_v1.md` | 3179 | `30186ff3143ca61446db209cc0e8e829246dbc408ab974b01c9aba050492950b` |
| `v1/camera/CAMERA.md` | 2815 | `96947040d1d99822631f59d877d5e0050b4724e585c3f1a1d6b267b4b63b215a` |
| `v1/camera/camera_rig.h` | 5439 | `65622fe93c9af362ba3fd3584bc2520e96a64c8a4fd0131351e3a1f6d82fa87d` |
| `v1/camera/engine_roadmap.md` | 743 | `637bdd3b48e415525a59e6557f4fb154c5e938996e1281bf487508d9b4d9659f` |
| `v1/camera/examples/comedy_hold.cpp` | 3304 | `765e607a8fd4b1839dfc84025493c9aec3eccf36cf937dc221cc5d2819e5d4ee` |
| `v1/camera/examples/reveal.cpp` | 2231 | `d86ad62ae55805c03d7385b7cb146f14d3f678f47158cca1478ba7f0c8c03f4b` |
| `v1/camera/examples/walk_one_take.cpp` | 2431 | `a8072f746840d099e10b289bdf2647fcd0be090958ff81c7f115f57b703329b9` |
| `v1/camera/planning.md` | 1857 | `adc0dcdb801bd6e6bda31c3c74a1fce907ceec6e573ec639c9b606098ab42d3b` |
| `v1/camera/quality.md` | 1521 | `82f1a87dbea926e8e0824b9f2e36d0631812dde627b4e3d5579d4fdfa039423b` |
| `v1/camera/techniques.md` | 2217 | `1c342b3fe5473cebf2e72ad9241641f34ac482014fc2ca6b85ff3bbb7db3c669` |
| `v1/previews/COMEDY_v1.mp4` | 3005193 | `c174a48f924755028b98856002a305f35bc2a58cea8d717818c859b8cc929ea4` |
| `v1/previews/REVEAL_v1.mp4` | 4264755 | `44049d7ffc0712e019ffaf272d31f8be86eac653d995ec0bd1ce45ce677f3588` |
| `v1/previews/WALKING_v1.mp4` | 5888632 | `e0ccf293ef9592cf9899cf4e1983026d70eb565a4f45290af8aa0b85cffb42e8` |
| `v2/CAMERA_CHANGES_v1-to-v2.diff` | 11854 | `0b9f15e80e0fc613a3cf8af55d8b1ba7387c75a2d3508a576a02dca9392d1106` |
| `v2/CAMERA_PATCH_v2.patch` | 4125 | `1dc573622f5043d421c9706cd4e313cf947e80e0501fd9082774985e7ef53240` |
| `v2/CAMERA_REPORT_v2.md` | 3857 | `c17683bf5c10f4d5eee93845b5a50b02716d6b62576501a4cb5eace972d69d18` |
| `v2/camera/CAMERA.md` | 2815 | `96947040d1d99822631f59d877d5e0050b4724e585c3f1a1d6b267b4b63b215a` |
| `v2/camera/camera_rig.h` | 6052 | `1c5cb0e7dcd85e8f9a5df43bfe4c45910bf6b2f10e3ca2b60fb14266b61e0754` |
| `v2/camera/engine_roadmap.md` | 743 | `637bdd3b48e415525a59e6557f4fb154c5e938996e1281bf487508d9b4d9659f` |
| `v2/camera/examples/comedy_hold.cpp` | 3331 | `3b09009d3516a3d54cd8c049906c2f8d75845a8891a53edc0f8798f85c8c9a91` |
| `v2/camera/examples/reveal.cpp` | 2620 | `ef2e6bb301ae71ff80a626110987d7cab892e7323daac06836c3d90f46e97725` |
| `v2/camera/examples/walk_one_take.cpp` | 2431 | `a8072f746840d099e10b289bdf2647fcd0be090958ff81c7f115f57b703329b9` |
| `v2/camera/planning.md` | 1857 | `adc0dcdb801bd6e6bda31c3c74a1fce907ceec6e573ec639c9b606098ab42d3b` |
| `v2/camera/quality.md` | 2309 | `dc0f67cb1ac53ab95832ac0f33d0b51681948a83848a91a7f849840e0b26befb` |
| `v2/camera/techniques.md` | 2542 | `89d9cc98f680e8c8119234e0f78920abb9bea5ccc3256ea8a5d670a67738a79f` |
| `v2/previews/COMEDY_v2.mp4` | 2989731 | `316d0df40ef190363bc04f5506997751bf5a2f51cb91fbf04915cf851d3bac40` |
| `v2/previews/REVEAL_v2.mp4` | 4189426 | `ac24cfef76642b35a4d071f8f02feb3cbb374ee0c850b40f4528c62bade9f82d` |
| `v2/previews/WALKING_v2.mp4` | 5888632 | `e0ccf293ef9592cf9899cf4e1983026d70eb565a4f45290af8aa0b85cffb42e8` |

## 3. Missing, duplicated, unexpected
- **Missing:** none. Each version has its report, patch, five camera documents, `camera_rig.h`, three examples and three videos; v2 also has the v1-to-v2 diff.
- **Unexpected:** none.
- **Identical pairs, v1 and v2 (expected):** `CAMERA.md`, `planning.md`, `engine_roadmap.md`, `walk_one_take.cpp`, the walking video.
- **Deliberately absent:** ZIP files, the engine and `SKILL.md`.

## 4. Manifest verification
- 32 rows for 33 files. The only file not listed is `MANIFEST.md` itself, as it states.
- No missing or extra entries; no path, size or hash mismatch.
- The "v1 to v2" column is correct for every v2 file.
- Kept old record: 13 shortened hashes. The 11 that correspond to stored files match. The other two are the module ZIPs, which are not stored.
- **Audit filename:** `MANIFEST.md:7` has `_1` in both the link text and the target, as does `README.md:9`. No Markdown file contains the name without `_1`. No correction is needed.

### Origin labels
| Label | What was checked |
|---|---|
| v2 "Original v2 delivery" | 14 files identical to the delivered v2 module ZIP kept in the workspace |
| v1 camera sources "Surviving copy" | identical to the archive's v1 ZIP; `reveal.cpp` and `comedy_hold.cpp` also match copies saved before v2 work |
| v1 patch "Reconstructed", report "Restored", videos "Re-rendered" | consistent with the version history; **their equality to the first delivery cannot be verified** |

## 5. SHA-256
All 32 manifest hashes match the cloned files.

## 6. Historical consistency
- Git shows every `v1/` and `v2/` file added once, in `07059c4`, and none changed since. Only `README.md` was modified.
- Git history starts at the upload. Before that, the first v1 ZIP and videos were overwritten in the workspace; `VERSION_HISTORY.md` records this.
- Both patches apply to a clean copy of the original skill. The v1-to-v2 diff matches a freshly generated one.
- `README.md` agrees with the contents.

## 7. Findings F1 to F10
Paths are under `v2/camera/`.

| # | Finding | Source evidence | Result today |
|---|---|---|---|
| F1 | A not-a-number camera position gives 0 warnings | `camera_rig.h:66-99`, `check` | **Holds.** Re-run: 0 warnings |
| F2 | `step` is not validated and problems are missed | `camera_rig.h:57` (`Check::step`), `:72-74` | **Holds.** Same turned-away camera: default 1 warning, `step = 0` 0, `step = -0.1` 0 |
| F3 | `glide` accepts not-a-number single key time, positions and query time, and an infinite time | `camera_rig.h:17-24`, `glide`; the loop at `:19` starts at key 2 | **Holds.** Re-run: each returns not-a-number with no error |
| F4 | Comment says a jump is not followed | `camera_rig.h:47` against `quality.md:26` | **Holds** |
| F5 | "Silent hold under a second", but 1.95 s has no speech | `examples/comedy_hold.cpp:2`; talk off at `:27` (2.4 s), reaction at `:28` (4.35 s); camera still from 3.4 s at `:39-40` | **Holds.** Whether it breaks the narration rule (`reference/story.md:83`, not in this repository) is a judgement: the examples have no narration |
| F6 | Close-up has less space above the hair in v2 | `examples/comedy_hold.cpp:55` | **Holds.** Frames at 7.0 s: about 19 % in v1, 11 % in v2, measured by eye |
| F7 | "Jumps" wording; Ivy's position never rises | `examples/reveal.cpp:16-21` has no later `.at` key; `:20` is a face and `pop`; wording at `:24` | **Holds** (by reading) |
| F8 | Field of view animates 68 to 62 but the technique table omits it | `examples/reveal.cpp:38`; `techniques.md:9` | **Holds** |
| F9 | Occlusion test samples 39 points to the head centre only | `camera_rig.h:89-90` | **Holds** (by reading) |
| F10 | Default head radius 0.31 for every character | `camera_rig.h:52`, `Subject::radius` | **Holds** (by reading) |

Also re-run: `glide` did not overshoot in six patterns, and has no speed limit (1000 m/s in the extreme case). Empty, equal and reversed keys stop with an error. All three v2 examples compile against the unchanged engine. They were not re-rendered in this check.

## 8. Preview properties
All are H.264 High, 540x960, 30 fps, no audio, and decode without errors.

| Video | Duration | Frames | Bytes |
|---|---|---|---|
| `v1/previews/WALKING_v1.mp4` | 8.0 s | 240 | 5888632 |
| `v1/previews/REVEAL_v1.mp4` | 6.0 s | 180 | 4264755 |
| `v1/previews/COMEDY_v1.mp4` | 7.8 s | 234 | 3005193 |
| `v2/previews/WALKING_v2.mp4` | 8.0 s | 240 | 5888632 |
| `v2/previews/REVEAL_v2.mp4` | 6.0 s | 180 | 4189426 |
| `v2/previews/COMEDY_v2.mp4` | 7.8 s | 234 | 2989731 |

## 9. Discrepancies needing correction
1. **F6 wording:** `v2/CAMERA_REPORT_v2.md:12` and `VERSION_HISTORY.md` (v2 changes) say the close-up gained headroom. It has less space than v1.
2. **F7 wording:** `v2/CAMERA_REPORT_v2.md:11` and `VERSION_HISTORY.md` say Ivy jumps.
3. **F5 claim:** `v1/CAMERA_REPORT_v1.md:43` and `examples/comedy_hold.cpp:2` (both versions' example header) say the silent hold is under a second.
4. **Audit layout:** the audit's sections 1 to 3 describe the earlier ZIP layout, including ZIPs, parts and an older `MANIFEST.md` that are not in this repository. It is accurate as a historical record only.
5. **Manifest after this report:** `MANIFEST.md` will not list this file. It was left unchanged.

## 10. Recommended next steps (none done)
1. Record items 1 to 3 in a new errata file; leave historical files as they are.
2. Approve a `MANIFEST.md` update for this report.
3. In a future v3: fix F1 to F4 and F8, and correct the comments.
4. Decide on comedy timing (F5) and close-up headroom (F6).
5. Watch the videos in real time.

## Not verified
Full-size render, narration, captions, real graphics card, Windows or macOS, pickup by a fresh Claude Code session, GitHub web rendering, real-time viewing of the videos.
