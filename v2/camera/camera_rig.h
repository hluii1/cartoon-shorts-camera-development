// Technical helpers for camera work. No creative choices in here: see CAMERA.md.
// Copy this file beside your scene, then:  #include "camera_rig.h"
// Everything is a pure function of the time, so frames can be drawn in any order.
#pragma once
#include "kit.h"
#include <stdexcept>
#include <string>

namespace rig {
using namespace rk;

// ---------------------------------------------------------------- moving values
struct CamKey { double t; vec3 v; };          // not "Key": the engine already has rk::Key for actors

/** A smooth value through keys, without overshoot. Two equal values in a row = the camera rests there.
    Needs at least one key (one key = a constant) and every key later than the one before; anything else throws. */
inline vec3 glide(const std::vector<CamKey>& k, double t) {
  if (k.empty()) throw std::runtime_error("camera_rig error: glide() was given no keys");
  for (size_t i = 1; i < k.size(); i++)
    if (!(k[i].t > k[i - 1].t))      // also catches a time that is not a number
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
/** Middle of the head. Height comes from the actor's first pose; a later crouch or jump is not followed. */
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
  std::map<std::string, std::pair<double, double>> open; std::vector<std::string> lines;
  auto say = [&](const std::string& what, std::pair<double, double> s) {
    char b[300]; std::snprintf(b, sizeof b, "camera check (warning, not an error) %s %.1f-%.1f s: %s", shot, s.first, s.second, what.c_str()); lines.push_back(b);
  };
  int n = (int)std::lround(length / c.step);
  for (int i = 0; i <= n; i++) {
    double t = std::min(length, i * c.step);
    Camera cam; w.camera(t, cam);
    std::vector<std::string> bad;
    for (const Box& b : c.boxes) if (inside(b, cam.pos, c.margin)) bad.push_back("camera in or too near " + b.name);
    for (const Subject& s : c.subjects) {
      if (t < s.from || t > s.to) continue;
      vec3 p = s.head(t);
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
  return (int)lines.size();
}
}  // namespace rig
