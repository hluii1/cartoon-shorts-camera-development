#!/usr/bin/env python3
"""Runs the technical tests of the release candidate. No pictures are rendered. Usage: python3 tests/verify.py"""
import os, re, shutil, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
SKILL = Path(os.environ.get("CAMERA_SKILL", HERE.parent / "cartoon-shorts")).resolve()
CAM = SKILL / "camera"
REPO = Path(os.environ.get("CAMERA_REPO", "/home/claude/cartoon-shorts-camera-development"))
ENV = dict(os.environ, EGL_PLATFORM="surfaceless", LIBGL_ALWAYS_SOFTWARE="1", RK_ROOT=str(SKILL / "engine"))


def scene_output(work, name):
    """Builds a scene and lists its shots, which runs the scene's checks without drawing."""
    r = subprocess.run([sys.executable, str(SKILL / "scripts/short.py"), "shots", f"{name}.cpp"], cwd=work, env=ENV, capture_output=True, text=True)
    binary = work / "out/.build" / name
    if not binary.exists():
        sys.exit(f"{name} did not build:\n{r.stdout}{r.stderr}")
    r = subprocess.run([str(binary), "shots", name], cwd=SKILL / "engine", env=ENV, capture_output=True, text=True)
    return r.returncode, r.stderr


def main():
    work = Path(tempfile.mkdtemp(prefix="verify_"))
    for f in [CAM / "camera_rig.h", *HERE.glob("*.cpp"), *(CAM / "examples").glob("*.cpp")]:
        shutil.copy(f, work)
    for src, name in [("dev/pilot-01/eval/results/t4_comedy.cpp", "t4_comedy_copy.inc"),
                      ("dev/pilot-01/skill/camera/examples/closeup_headroom.cpp", "pilot_closeup_copy.inc"),
                      ("v2/camera/examples/comedy_hold.cpp", "v2_comedy_copy.inc")]:
        shutil.copy(REPO / src, work / name)
    results = []

    def expect(label, scene, pattern, present=True):
        code, err = scene_output(work, scene)
        ok = code == 0 and bool(re.search(pattern, err)) == present
        results.append(ok)
        print(f"{'ok    ' if ok else 'FAILED'} {label}")

    code, err = scene_output(work, "bad_inputs")
    cases = re.findall(r"error-test (.+): (ok|FAILED)", err)
    for name, state in cases:
        results.append(state == "ok")
        print(f"{'ok    ' if state == 'ok' else 'FAILED'} bad input: {name}")
    results.append(code == 0 and len(cases) == 37)
    print(f"{'ok    ' if results[-1] else 'FAILED'} bad-input scene ran all cases ({len(cases)}), exit {code}")
    expect("T4 camera movement is caught", "probe_t4", r"stillness check \(warning.*3\.00-7\.55 s: FAIL")
    expect("old close-up: whole silence fails", "probe_old_closeup", r"2\.40-6\.70 s: FAIL")
    expect("old close-up: 3.4-6.0 s passes", "probe_old_closeup", r"3\.40-6\.00 s: PASS")
    expect("old close-up: creeping close shot fails", "probe_old_closeup", r"6\.00-7\.80 s: FAIL")
    expect("v2 comedy example fails the new rule", "probe_old_comedy", r"2\.40-6\.70 s: FAIL")
    for scene, window in [("comedy_hold", "2.40-6.70"), ("closeup_headroom", "2.40-6.70"), ("listener_reveal", "3.60-6.40")]:
        expect(f"{scene}: silence {window} passes", scene, re.escape(window) + " s: PASS")
    for scene, window in [("walk_one_take", "4.30-8.00"), ("reveal", "3.60-6.00")]:
        expect(f"{scene}: silence {window} passes", scene, re.escape(window) + " s: PASS")
    shutil.rmtree(work, ignore_errors=True)
    print(f"{sum(results)}/{len(results)} passed")
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()
