# cartoon-shorts-camera-development

Versioned development, testing, documentation, and previews of the cartoon-shorts camera module.

**Latest: v2. Ready for review, not approved for installation.** No v3 exists.

## Start here
1. [Version history](VERSION_HISTORY.md)
2. [Audit of v1 and v2](AUDITS/CAMERA_ARCHIVE_AUDIT_v1-v2_1.md): findings F1 to F10, including corrections to claims in the v2 report
3. [v2 report](v2/CAMERA_REPORT_v2.md), [v2 patch](v2/CAMERA_PATCH_v2.patch), [v1 to v2 diff](v2/CAMERA_CHANGES_v1-to-v2.diff)
4. [camera_rig.h](v2/camera/camera_rig.h) and [examples](v2/camera/examples)
5. [Manifest](MANIFEST.md): where each file came from, with SHA-256
6. [Verification report](AUDITS/CAMERA_ARCHIVE_VERIFICATION_v1-v2_r1.md) of the uploaded archive
7. [Errata](AUDITS/CAMERA_ARCHIVE_ERRATA_v1-v2.md): wording errors in historical files

## Previews
| | v1 (re-rendered) | v2 |
|---|---|---|
| Walking one-take | [play](v1/previews/WALKING_v1.mp4) | [play](v2/previews/WALKING_v2.mp4) |
| Reveal | [play](v1/previews/REVEAL_v1.mp4) | [play](v2/previews/REVEAL_v2.mp4) |
| Comedy hold | [play](v1/previews/COMEDY_v1.mp4) | [play](v2/previews/COMEDY_v2.mp4) |

## Read before reviewing
- **v1 is a rebuild.** Its sources are a surviving copy; its patch is reconstructed, its report restored and its videos re-rendered. They are not proven identical to the first delivery.
- **Not included:** the cartoon-shorts engine and `SKILL.md`. The module needs both, so it cannot be built from this repository alone.
- **Nothing here is installed.** The patches have not been applied to the original project.
- The audit describes the archive as it was before this upload, when it was held as ZIP files.
