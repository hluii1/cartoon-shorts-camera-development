# Camera skill: release candidate 2

Same as release candidate 1 except that `examples/reveal.cpp` and `examples/walk_one_take.cpp` now hold still during their silent reactions (3.6 to 6.0 s and 4.3 to 8.0 s), and both declare the span to `rig::still`. Renders of the other three examples and the fresh-agent evidence are carried over from RC1. RC1 is unchanged.

**Status: release candidate. Not approved for installation. Nothing here has been installed into cartoon-shorts.**

**Manual review: videos 1 to 5 passed the owner's review. Video 6 (the fresh-agent scene) has not been manually reviewed.** See [REVIEW.md](REVIEW.md).

## The rule this candidate adds
During an intended silent reaction the camera holds one completely stationary framing: no move, creep, push, pan, zoom, roll, reframing or cut. The silence ends at the next spoken word or its caption, whichever comes first, or with the scene. With no preceding dialogue it starts when the intended reaction starts. There is no fixed maximum length.

Close-ups of reactions: 19 % above the hair, 17 to 21 % accepted.

## Contents
| Path | What |
|---|---|
| `skill/camera/` | the complete camera module: procedure, guidance, `camera_rig.h`, five examples |
| `skill/patches/master_skill_docs.patch` | changes to `SKILL.md` and `reference/{cookbook,directing,story}.md`, against the original |
| `tests/` | the 48 checks |
| `evidence/renders/` | half-size previews, logs, contact sheets |
| `evidence/fresh_agent/` | one fresh-agent comedy run, with [findings](evidence/fresh_agent/FINDINGS.md) |
| `evidence/checks/` | test output and protected-file checks |
| [KNOWN_LIMITATIONS.md](KNOWN_LIMITATIONS.md) | read before approving |
| [REVIEW.md](REVIEW.md) | the owner's manual review of the videos |
| `MANIFEST.md` | SHA-256 of every file |

The engine and the rest of the original project are not included.

## Previews
- [Comedy hold](evidence/renders/comedy_hold_preview.mp4)
- [Close-up headroom](evidence/renders/closeup_headroom_preview.mp4)
- [Listener reveal](evidence/renders/listener_reveal_preview.mp4)
- [Walking one-take](evidence/renders/walk_one_take_preview.mp4) and [reveal](evidence/renders/reveal_preview.mp4) (corrected in RC2)
- [Fresh-agent scene](evidence/fresh_agent/guess_age_preview.mp4) (not manually reviewed)

## Run the tests
From the repository root, with your own copy of cartoon-shorts:

    cp -a /path/to/cartoon-shorts /tmp/cs
    (cd /tmp/cs && git init -q . && git apply /path/to/repo/dev/release-candidate-2/skill/patches/master_skill_docs.patch)
    cp -a dev/release-candidate-2/skill/camera /tmp/cs/camera
    CAMERA_SKILL=/tmp/cs CAMERA_REPO=$PWD python3 dev/release-candidate-2/tests/verify.py

It needs Python 3, a C++ compiler and the engine's graphics libraries. It reads three older files from `v2/` and `dev/pilot-01/`.

## Results
| Check | Result |
|---|---|
| Test suite, after the final corrections | 48/48 ([output](evidence/checks/verify_output_final.txt)) |
| Same, on a copy rebuilt from this folder | 48/48 |
| Old pilot close-up, whole silence | fails, as required (creeps after 6.0 s) |
| Same, 3.4 to 6.0 s alone | passes |
| Corrected examples | stillness passes |
| Headroom measured on preview frames | 17.5 to 19.8 % |
| Unchanged v2 examples, old and new header (RC1 check) | byte-identical to archived videos |
| Corrected walking and reveal examples | stillness passes |
| `engine/` | identical to the original |

The three carried-over example videos were rendered with the same header and example sources as RC2. The reveal and walking videos were rendered from the corrected sources.
