// Listener reveal: Max, "completely alone" in a meadow. Two people have been behind him all along.
// One take. Looking toward -z, +x is on the RIGHT of the picture.
// Hidden two ways: outside the first framing, and switched off until the pull back starts (while still out of frame).
// The pull back lands before his last word ends, so nothing moves during the silent reaction (3.6 s to the end).
#include "kit.h"
#if __has_include("camera_rig.h")
#include "camera_rig.h"
#else
#include "../camera_rig.h"
#endif
using namespace rk;

namespace {
std::shared_ptr<World> aloneShot() {
  auto w = std::make_shared<World>("country");
  w->sun({0.12, 0.8, 0.58});                       // high and from the camera side: no shadow reaches into the close framing
  breathe(*w, {.place = "field"});
  Mat grass = surf("#748c38", {.pattern = Pat::Grass}), tuft = surf("#5f7a2c"), earth = surf("#a9794a", {.pattern = Pat::Dirt}),
      wood = surf("#7a573a", {.pattern = Pat::Planks, .w = 0.9, .h = 0.14}), rock = surf("#8b8f94", {.pattern = Pat::Rock}),
      far = surf("#6f8450"), white = surf("#f4efdf"), yellow = surf("#f2c23c");
  N set = group(); rng r(7);
  set->add(box({700, 0.4, 700}, {0, -0.2, 0}, grass));
  set->add(box({1.7, 0.4, 300}, {0.1, -0.188, -140}, earth));
  // fence running to the horizon on the left, and a short cross fence on the right
  for (int i = 0; i < 30; i++) { double z = 1.5 - i * 2.4; set->add(box({0.13, 1.05, 0.13}, {-2.7, 0.52, z}, wood)); if (i) for (double y : {0.45, 0.85}) set->add(box({0.05, 0.11, 2.4}, {-2.7, y, z + 1.2}, wood)); }
  for (int i = 0; i < 6; i++) { double x = 3.0 + i * 1.6; set->add(box({0.13, 1.05, 0.13}, {x, 0.52, -4.5}, wood)); if (i) for (double y : {0.45, 0.85}) set->add(box({1.6, 0.11, 0.05}, {x - 0.8, y, -4.5}, wood)); }
  // grass tufts, flowers, stones
  for (int i = 0; i < 900; i++) {
    double x = (r() - 0.5) * 16, z = 3 - 18 * r() * r(); if (std::abs(x - 0.1) < 0.95) continue;
    for (int k = 0; k < 3; k++) { double h = 0.07 + 0.14 * r(); set->add(bar({x + 0.04 * k, 0, z}, {x + 0.04 * k + 0.07 * (r() - 0.5), h, z}, 0.012, tuft)); }
    if (i % 5 == 0) set->add(mesh(sphereGeo(0.028, 8, 6), i % 10 ? white : yellow, {x, 0.17, z}));
  }
  for (int i = 0; i < 34; i++) { double s = 0.07 + 0.22 * r(); auto m = mesh(sphereGeo(1, 9, 6), rock, {(r() < 0.5 ? -1 : 1) * (1.1 + 7 * r()), s * 0.2, 2 - 26 * r()}); m->scl = {s * 1.4, s * 0.8, s}; m->rot = euler(0, r() * 6, 0); set->add(m); }
  // a signpost and a stump
  set->add(box({0.11, 1.5, 0.11}, {2.6, 0.75, -3.1}, wood)); set->add(box({0.75, 0.2, 0.05}, {2.75, 1.38, -3.04}, wood)); set->add(box({0.65, 0.18, 0.05}, {2.45, 1.12, -3.04}, wood));
  set->add(mesh(cylinderGeo(0.26, 0.32, 0.42, 12), wood, {-1.9, 0.21, -3.2}));
  // rolling hills far away
  for (int i = 0; i < 11; i++) { auto m = mesh(sphereGeo(1, 24, 14), far, {-150 + 30.0 * i + 8 * r(), -2, -150 - 30 * r()}); m->scl = {28 + 14 * r(), 9 + 9 * r(), 20}; set->add(m); }
  w->add(bake(set));
  for (int i = 0; i < 12; i++) w->add(tree({(i % 2 ? 1 : -1) * (4.6 + 5 * r()), 0, -7.0 - 6 * i}, {.h = 4.6 + 2.4 * r(), .seed = i + 3., .detail = i < 4 ? 0.8 : 0.4}));

  // Max, on the phone
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {0, 0, 0}})); w->add(max->node);
  const vec3 ear{-0.29, 1.40, 0.10};
  N phone = group();
  phone->add(box({0.095, 0.2, 0.025}, {0, 0, 0}, surf("#23252c"), {.r = 0.012}));
  phone->add(box({0.03, 0.03, 0.01}, {-0.018, 0.06, 0.016}, surf("#8fa6c8")));
  for (auto& k : phone->kids) k->cast = false;
  phone->pos = ear; phone->rot = euler(0, 0, -0.22); w->add(phone);
  const vec3 hold = ear + vec3{-0.02, -0.09, 0.02};
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gripL = hold, .tilt = -4, .talk = "calm"});
  max->key({.t = 0.55, .dur = 0.2, .ease = "back", .face = "happy", .tilt = 3, .handR = vec2{78, 62}});      // "completely alone"
  max->key({.t = 1.35, .dur = 0.3, .handR = vec2{96, 40}, .yaw = 0.25});                                   // "out here"
  max->key({.t = 2.0, .dur = 0.12, .talk = "off"});
  max->key({.t = 2.05, .dur = 0.25, .face = "content", .handR = vec2{30, 112}, .yaw = 0.0});
  max->key({.t = 2.25, .dur = 0.08, .talk = "calm", .tilt = -3});
  max->key({.t = 3.12, .dur = 0.12, .talk = "off"});
  max->key({.t = 3.15, .dur = 0.2, .face = "relieved", .tilt = -6, .pitch = -0.15});                       // savouring the silence
  max->key({.t = 4.75, .dur = 0.08, .eyes = "open", .gaze = vec2{1, 0}});                                   // ...eyes to one side
  max->key({.t = 5.15, .dur = 0.08, .gaze = vec2{-1, 0}});                                                  // ...and the other
  max->key({.t = 5.5, .dur = 0.06, .face = "panic", .pop = 1});
  max->key({.t = 5.56, .dur = 0.14, .ease = "back", .tilt = 2, .pitch = 0.0, .sweat = 1});
  max->blink({1.15, 2.1});
  max->live(*w);

  // the two who have been there all along
  auto gus = w->keep(std::make_shared<Actor>("gus", ActorOpt{.at = {-1.13, 0, -0.35}})); w->add(gus->node);
  gus->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "pockets", .gaze = vec2{1, 0}, .yaw = 0.45, .tilt = 6});
  gus->key({.t = 5.62, .dur = 0.14, .face = "suspicious", .tilt = 9});
  gus->blink({4.35}); gus->live(*w);
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {1.13, 0, -0.35}})); w->add(ivy->node);
  ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .eyes = "open", .mouth = "flat", .gaze = vec2{-1, 0}, .yaw = -0.45, .tilt = -7});
  ivy->key({.t = 4.45, .dur = 0.12, .browL = -14.0});
  ivy->blink({4.05, 5.3}); ivy->live(*w);
  // switched off until the camera starts to pull back: no sleeve, hair or shadow can give them away
  w->lateTick([=](double t, World&) { gus->node->visible = ivy->node->visible = t >= 3.1; });

  w->nearShadow = {{0, 0, -1}, 14}; w->farShadow = {{0, 0, -40}, 130, 420};
  w->camera = cameraPath({{.t = 0, .p = {0.1, 1.38, 1.65}, .look = vec3{0.0, 1.28, 0}, .fov = 70, .creep = 0.05},
                          {.t = 3.55, .move = 0.45, .p = {0.02, 1.36, 3.35}, .look = vec3{0.0, 1.14, 0}, .fov = 72, .ease = "soft"}});
  return w;
}
}  // namespace

RK_SCENE(listener_reveal) {
  Film f = joinShots({{"alone", 6.4, aloneShot}});
  f.captions = {{"I'm", 0.1, 0.4}, {"completely", 0.4, 0.95}, {"alone", 0.95, 1.4}, {"out here.", 1.4, 2.1},
                {"It's", 2.25, 2.5}, {"perfectly", 2.5, 2.95}, {"quiet.", 2.95, 3.6}};
  rig::still(f, {{3.6, 6.4}});
  return f;
}
