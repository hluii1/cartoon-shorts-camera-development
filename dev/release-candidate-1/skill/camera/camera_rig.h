// Technical helpers for camera work. No creative choices in here: see CAMERA.md.
// Copy this file beside your scene, then:  #include "camera_rig.h"
// Everything is a pure function of the time, so frames can be drawn in any order.
#pragma once
#include "kit.h"
#include <cmath>
#include <stdexcept>
#include <string>

namespace rig {
using namespace rk;

// ---------------------------------------------------------------- values
inline bool finite(double v) { return std::isfinite(v); }
inline bool finite(vec3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); }

// ---------------------------------------------------------------- moving values
struct CamKey { double t; vec3 v; };          // not "Key": the engine already has rk::Key for actors

/** A smooth value through keys, without overshoot. Two equal values in a row = the camera rests there.
    Needs at least one key (one key = a constant), every key later than the one before, and only ordinary numbers
    (no NaN, no infinity) in the keys and the query time; anything else throws. */
inline vec3 glide(const std::vector<CamKey>& k, double t) {
  if (k.empty()) throw std::runtime_error("camera_rig error: glide() was given no keys");
  if (!finite(t)) throw std::runtime_error("camera_rig error: glide() was asked for a time that is not a finite number");
  for (size_t i = 0; i < k.size(); i++)
    if (!finite(k[i].t) || !finite(k[i].v)) throw std::runtime_error("camera_rig error: glide() key " + std::to_string(i + 1) + " holds a value that is not a finite number");
  for (size_t i = 1; i < k.size(); i++)
    if (!(k[i].t > k[i - 1].t))
      throw std::runtime_error("camera_rig error: glide() key " + std::to_string(i + 1) + " at " + std::to_string(k[i].t) + " s does not come after the key at " + std::to_string(k[i - 1].t) + " s");
  if (t <= k.front().t) return k.front().v;
  if (t >= k.back().t) return k.back().v;
  size_t i = 0; while (i + 2 < k.size() && t >= k[i + 1].t) i++;
  vec3 out;
  for (int c = 0; c < 3; c++) {
    auto slope = [&](size_t a) { return (k[a + 1].v[c] - k[a].v[c]) / (k[a + 1].t - k[a].t); };
    auto tangent = [&](size_t a) {   // zero at both ends, at holds and where the direction turns
      if (a == 0 || a + 1 == k.size()) return 0.0;
      double l = slope(a - 1), r = slope(a);
      return l * r <= 0 ? 0.0 : 2 * l * r / (l + r);
    };
    double h = k[i + 1].t - k[i].t, u = (t - k[i].t) / h, u2 = u * u, u3 = u2 * u;
    out[c] = (2 * u3 - 3 * u2 + 1) * k[i].v[c] + (u3 - 2 * u2 + u) * h * tangent(i) + (-2 * u3 + 3 * u2) * k[i + 1].v[c] + (u3 - u2) * h * tangent(i + 1);
  }
  return out;
}

// ---------------------------------------------------------------- targets
/** Where an actor stands at time t, evened out over `span` seconds so a follow does not jerk when he starts or stops.
    World coordinates only for actors added straight to the world (not to a car). */
inline vec3 feet(const Actor& a, double t, double span = 0.3) {
  vec3 sum{}; double total = 0;
  for (int i = -3; i <= 3; i++) { double w = 4 - std::abs(i); sum += a.placeAt(t + span * i / 3) * w; total += w; }
  return sum / total;
}
/** Middle of the head. Where the figure stands follows its keys, so a jump keyed as a higher `.at` is followed.
    The head height comes from the first keyed pose, so a later crouch or sit is not. */
inline vec3 head(const Actor& a, double t) { return a.placeAt(t) + vec3{0, a.headAbove(), 0}; }

// ---------------------------------------------------------------- checks (warnings only)
struct Box { vec3 lo, hi; std::string name; };                                   // something the camera must not enter or look through
struct Subject { std::string name; std::function<vec3(double)> head; double from = 0, to = 1e9; double radius = 0.31; };

struct Check {
  std::vector<Subject> subjects;
  std::vector<Box> boxes;                                                        // only what is listed here is checked
  double margin = 0.25, edge = 0.03, capTop = 0.62, capBottom = 0.78, step = 0.1;
};

inline bool inside(const Box& b, vec3 p, double m) {
  return p.x > b.lo.x - m && p.x < b.hi.x + m && p.y > b.lo.y - m && p.y < b.hi.y + m && p.z > b.lo.z - m && p.z < b.hi.z + m;
}

/** Call after the actors and w->camera are set, with the length of the shot. Prints what looks wrong and returns how many
    problems there are. It never stops a render. The word "error" in the line is what makes short.py show it. */
inline int check(World& w, double length, const Check& c, const char* shot = "shot") {
  if (!w.camera) return 0;
  if (!finite(length) || length < 0) { std::fprintf(stderr, "camera check (warning, not an error) %s: the length is not a number of seconds, nothing was checked\n", shot); return 1; }
  double step = c.step; int bad_input = 0;
  if (!finite(step) || !(step > 0) || step > std::max(length, 0.1)) {
    std::fprintf(stderr, "camera check (warning, not an error) %s: step %g cannot be used, 0.1 used instead\n", shot, step); step = 0.1; bad_input = 1;
  }
  std::map<std::string, std::pair<double, double>> open; std::vector<std::string> lines;
  auto say = [&](const std::string& what, std::pair<double, double> s) {
    char b[300]; std::snprintf(b, sizeof b, "camera check (warning, not an error) %s %.1f-%.1f s: %s", shot, s.first, s.second, what.c_str()); lines.push_back(b);
  };
  int n = (int)std::lround(length / step);
  for (int i = 0; i <= n; i++) {
    double t = std::min(length, i * step);
    Camera cam; w.camera(t, cam);
    std::vector<std::string> bad;
    if (!finite(cam.pos) || !finite(cam.forward()) || !finite(cam.fov)) bad.push_back("the camera position, aim or field of view is not a finite number");
    for (const Box& b : c.boxes) if (inside(b, cam.pos, c.margin)) bad.push_back("camera in or too near " + b.name);
    for (const Subject& s : c.subjects) {
      if (t < s.from || t > s.to) continue;
      vec3 p = s.head(t);
      if (!finite(p)) { bad.push_back(s.name + "'s head position is not a finite number"); continue; }
      if (cam.view().point(p).z > -cam.near) { bad.push_back(s.name + " is behind the camera"); continue; }
      mat4 m = cam.proj(1080.0 / 1920.0) * cam.view();
      auto screen = [&](vec3 q) { vec3 v = m.project(q); return vec2{(v.x + 1) / 2, (1 - v.y) / 2}; };   // 0..1, from top left
      vec3 right = cam.rot * vec3{1, 0, 0}, up = cam.rot * vec3{0, 1, 0};
      double x0 = screen(p - right * s.radius).x, x1 = screen(p + right * s.radius).x;
      double y0 = screen(p + up * s.radius).y, y1 = screen(p - up * s.radius).y;
      if (x0 < c.edge || x1 > 1 - c.edge || y0 < c.edge || y1 > 1 - c.edge) bad.push_back(s.name + "'s head leaves the safe area");
      if (y1 > c.capTop && y0 < c.capBottom) bad.push_back(s.name + "'s head is in the caption band");
      for (const Box& b : c.boxes)
        for (int k = 1; k < 40; k++) if (inside(b, mix(cam.pos, p, k / 40.0), 0)) { bad.push_back(b.name + " hides " + s.name); break; }
    }
    for (auto it = open.begin(); it != open.end();) {
      if (std::find(bad.begin(), bad.end(), it->first) == bad.end()) { say(it->first, it->second); it = open.erase(it); } else ++it;
    }
    for (auto& k : bad) { auto it = open.find(k); if (it == open.end()) open[k] = {t, t}; else it->second.second = t; }
  }
  for (auto& o : open) say(o.first, o.second);
  for (auto& l : lines) std::fprintf(stderr, "%s\n", l.c_str());
  return (int)lines.size() + bad_input;
}

// ---------------------------------------------------------------- stillness and headroom
/** A span of film time, in seconds, in which the camera must not change at all: from `from` up to, not including, `to`. */
struct Window { double from, to; };

/** Call in RK_SCENE on the finished film, with every silent reaction. Looks at the camera the renderer will use on every
    frame (30 a second) of each window: position, aim, roll, field of view, and no cut. Returns the number of windows that fail. */
inline int still(const Film& f, const std::vector<Window>& windows) {
  int failed = 0;
  for (const Window& s : windows) {
    if (!finite(s.from) || !finite(s.to) || s.from < 0 || !(s.to > s.from) || s.to > f.to + 1e-6) {
      std::fprintf(stderr, "stillness check (warning, not an error) %g-%g s: not a span inside the film, nothing was checked\n", s.from, s.to); failed++; continue;
    }
    World* first = nullptr; vec3 pos, fwd, up; double fov = 0; double movedFrom = -1, movedTo = -1, cutAt = -1;
    for (int i = (int)std::ceil(s.from * 30 - 1e-6); i < s.to * 30 - 1e-6; i++) {
      double t = i / 30.0;
      World* w = f.pick ? f.pick(t) : f.world.get();
      w->update(f.clock ? f.clock(t) : t);
      vec3 p = w->cam.pos, a = w->cam.forward(), u = w->cam.rot * vec3{0, 1, 0};
      if (!first) { first = w; pos = p; fwd = a; up = u; fov = w->cam.fov; }
      if (w != first && cutAt < 0) cutAt = t;
      auto far = [](vec3 x, vec3 y) { return std::abs(x.x - y.x) > 1e-5 || std::abs(x.y - y.y) > 1e-5 || std::abs(x.z - y.z) > 1e-5; };
      if (!finite(p) || !finite(a) || !finite(w->cam.fov) || far(p, pos) || far(a, fwd) || far(u, up) || std::abs(w->cam.fov - fov) > 1e-5) {
        if (movedFrom < 0) movedFrom = t; movedTo = t;
      }
    }
    if (!first) { std::fprintf(stderr, "stillness check (warning, not an error) %.2f-%.2f s: no frame in this span\n", s.from, s.to); failed++; continue; }
    if (cutAt >= 0) std::fprintf(stderr, "stillness check (warning, not an error) %.2f-%.2f s: FAIL, cut at %.2f s\n", s.from, s.to, cutAt);
    if (movedFrom >= 0) std::fprintf(stderr, "stillness check (warning, not an error) %.2f-%.2f s: FAIL, camera differs from the first frame between %.2f and %.2f s\n", s.from, s.to, movedFrom, movedTo);
    if (cutAt >= 0 || movedFrom >= 0) failed++;
    else std::fprintf(stderr, "stillness check (not an error) %.2f-%.2f s: PASS, camera still\n", s.from, s.to);
  }
  return failed;
}

/** How far the top of the hair sits above the middle of the head, in metres, measured on rendered stills of a standing
    figure facing the camera. Only these characters were measured; for anybody else this returns 0: measure on a still. */
inline double hairAbove(const std::string& person) {
  if (person == "max") return 0.42;
  if (person == "ivy") return 0.325;
  if (person == "gus") return 0.265;
  return 0;
}

/** For a reaction close-up, inside its shot function: the gap above the hair as a share of the picture height, on every
    frame from `from` to `to` (the shot's own seconds). The aim is 0.19, accepted from 0.17 to 0.21. A calculation for an
    upright head: look at a still as well. Returns 1 if the gap leaves the range or cannot be worked out. */
inline int closeup(World& w, double from, double to, const std::function<vec3(double)>& head, double hair, const char* shot = "shot") {
  if (!w.camera || !finite(from) || !finite(to) || !(to > from) || !(hair > 0)) {
    std::fprintf(stderr, "headroom check (warning, not an error) %s: nothing measured (bad span, no camera, or no hair height)\n", shot); return 1;
  }
  double lo = 1e9, hi = -1e9;
  for (int i = (int)std::ceil(from * 30 - 1e-6); i < to * 30 - 1e-6; i++) {
    double t = i / 30.0; Camera cam; w.camera(t, cam);
    vec3 v = (cam.proj(1080.0 / 1920.0) * cam.view()).project(head(t) + vec3{0, hair, 0});
    double gap = (1 - v.y) / 2;
    if (!finite(gap)) { std::fprintf(stderr, "headroom check (warning, not an error) %s: not a finite number at %.2f s\n", shot, t); return 1; }
    lo = std::min(lo, gap); hi = std::max(hi, gap);
  }
  bool ok = lo >= 0.17 && hi <= 0.21;
  std::fprintf(stderr, "headroom check (%s) %s %.2f-%.2f s: %.1f%% to %.1f%% above the hair%s\n", ok ? "not an error" : "warning, not an error", shot, from, to, lo * 100, hi * 100, ok ? ", PASS" : ", outside 17-21%");
  return ok ? 0 : 1;
}
}  // namespace rig
