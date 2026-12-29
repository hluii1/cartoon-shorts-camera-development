// "Completely alone". One take: close on Max on the phone, then the camera pulls back and two listeners are there.
#include "kit.h"
using namespace rk;
namespace {
std::shared_ptr<World> aloneShot() {
  auto w = std::make_shared<World>("country"); w->sun({0.45, 0.8, 0.6}); breathe(*w, {.place = "field"});

  Mat grass = surf("#739440", {.pattern = Pat::Grass}), earth = surf("#b08a58", {.pattern = Pat::Dirt}), wood = surf("#7a593c", {.pattern = Pat::Planks}),
      rock = surf("#8d9196", {.pattern = Pat::Rock}), blade = surf("#5f8232"), white = surf("#f6f0de"), yellow = surf("#f2bf35"), hill = surf("#6f9457"), hill2 = surf("#8aa878");
  N set = group(); rng r(7);
  set->add(box({700, 0.4, 700}, {0, -0.2, 0}, grass));
  set->add(box({1.7, 0.4, 160}, {-3.4, -0.185, -70}, earth));
  // a fence that runs to the horizon
  for (int i = 0; i < 34; i++) { double z = -2.6 - i * 2.4, x = 2.5; set->add(box({0.14, 1.05, 0.14}, {x, 0.52, z}, wood, {.r = 0.02})); for (double y : {0.45, 0.85}) set->add(box({0.06, 0.11, 2.4}, {x, y, z - 1.2}, wood)); }
  // grass tufts and flowers, near ones carry the detail
  for (int i = 0; i < 520; i++) {
    double x = -7 + 14 * r(), z = 3.0 - 18 * r() * r();
    for (int j = 0; j < 4; j++) { double dx = 0.09 * (r() - 0.5), h = 0.08 + 0.13 * r(); set->add(bar({x + dx, 0, z}, {x + dx * 2.4, h, z + 0.04 * (r() - 0.5)}, 0.014, blade)); }
    if (i % 5 == 0) { double h = 0.16 + 0.16 * r(); set->add(bar({x, 0, z}, {x, h, z}, 0.01, blade)); set->add(mesh(sphereGeo(0.035, 9, 6), i % 2 ? white : yellow, {x, h, z})); }
  }
  for (int i = 0; i < 34; i++) { double s = 0.08 + 0.28 * r(); auto m = mesh(sphereGeo(1, 9, 6), rock, {(r() < 0.5 ? -1 : 1) * (2.0 + 7 * r()), s * 0.2, -1 - 30 * r()}); m->scl = {s * 1.4, s * 0.8, s}; m->rot = euler(0, r() * 6, 0); set->add(m); }
  // hills
  struct H { double x, z, rx, ry; bool far; };
  for (H q : {H{-38, -110, 40, 12, false}, H{34, -130, 46, 16, false}, H{-5, -190, 70, 17, true}, H{80, -170, 50, 24, true}, H{-85, -160, 55, 26, true}}) {
    auto m = mesh(sphereGeo(1, 40, 20), q.far ? hill2 : hill, {q.x, -1, q.z}); m->scl = {q.rx, q.ry, q.rx * 0.6}; set->add(m); }
  w->add(bake(set));
  w->add(tree({-5.6, 0, -8.5}, {.h = 5.6, .seed = 3, .detail = 0.9}));
  w->add(tree({5.4, 0, -13}, {.h = 6.4, .seed = 5, .detail = 0.8}));
  for (int i = 0; i < 14; i++) w->add(tree({(i % 2 ? 1 : -1) * (5.5 + 12 * r()), 0, -22.0 - 4.5 * i}, {.h = 4.5 + 2.5 * r(), .seed = i + 9., .detail = 0.35}));

  // Max, and the phone at his ear
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {0, 0, 0}})); w->add(max->node);
  const vec3 hold{0.29, 1.34, 0.09};
  max->key({.t = 0, .dur = 0, .face = "talk", .pose = "relaxed", .gaze = vec2{-0.3, 0}, .yaw = -0.12, .gripR = hold, .talk = "calm"});
  max->key({.t = 0.75, .dur = 0.2, .gaze = vec2{-0.85, -0.2}, .yaw = -0.35, .tilt = -3});                       // looks over the empty field
  max->key({.t = 1.55, .dur = 0.22, .face = "cheerful", .gaze = vec2{0.5, -0.1}, .yaw = 0.15, .tilt = 3});        // and the other way
  max->key({.t = 2.45, .dur = 0.14, .face = "relieved", .pitch = -0.18, .yaw = 0, .tilt = -5, .talk = "calm"});   // shuts his eyes to enjoy it
  max->key({.t = 3.25, .dur = 0.1, .talk = "off"});
  max->key({.t = 3.75, .dur = 0.1, .talk = "calm"}).key({.t = 4.25, .dur = 0.1, .talk = "off"});                  // "Just me."
  max->key({.t = 4.85, .dur = 0.07, .face = "spot", .gaze = vec2{-0.95, 0}, .pitch = 0, .tilt = 0});              // the eyes find one
  max->key({.t = 5.3, .dur = 0.07, .gaze = vec2{0.95, 0}});                                                       // and the other
  max->key({.t = 5.7, .dur = 0.06, .face = "nervousPeak", .gaze = vec2{0, 0}, .sweat = 1, .pop = 0.8});
  max->blink({1.5, 5.62}); max->live(*w);

  Mat body = surf("#2c2a36"), edge = surf("#514e60"), lens = surf("#c9d2e4");
  N phone = group();
  phone->add(box({0.085, 0.19, 0.022}, {0, 0, 0}, body, {.r = 0.01}));
  phone->add(box({0.036, 0.075, 0.006}, {-0.014, 0.048, 0.012}, edge, {.r = 0.002}));
  phone->add(mesh(sphereGeo(0.011, 10, 8), lens, {-0.018, 0.07, 0.015}));
  for (auto& k : phone->kids) k->cast = false;
  phone->pos = {0.285, 1.425, 0.12}; phone->rot = euler(0, 0, 0.3); w->add(phone);

  // the two listeners: there from the first frame, just outside the close picture
  auto gus = w->keep(std::make_shared<Actor>("gus", ActorOpt{.at = {-1.18, 0, -0.75}, .base = 0.35})); w->add(gus->node);
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {1.22, 0, -0.75}, .base = -0.35})); w->add(ivy->node);
  gus->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "pockets", .gaze = vec2{0.9, 0}, .yaw = 0.45, .tilt = 6});
  gus->key({.t = 4.95, .dur = 0.2, .gaze = vec2{0.95, 0}, .tilt = 9});
  ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.9, 0}, .yaw = -0.45, .tilt = -8});
  ivy->key({.t = 5.4, .dur = 0.1, .face = "cheerful", .gaze = vec2{-0.9, 0}});
  gus->blink({4.55}); ivy->blink({4.7, 4.95}); gus->live(*w); ivy->live(*w);

  w->nearShadow = {{0, 0.5, -0.5}, 10}; w->farShadow = {{0, 0, -30}, 100, 320};
  w->camera = cameraPath({
      {.t = 0, .p = {0.1, 1.45, 3.05}, .look = vec3{0.03, 1.32, 0}, .fov = 42, .creep = 0.06},
      {.t = 4.4, .p = {-0.12, 1.5, 4.0}, .look = vec3{0, 1.2, -0.2}, .fov = 62, .move = 0.75, .creep = 0.08, .ease = "soft"}});
  return w;
}
}  // namespace
RK_SCENE(reveal) {
  Film f = joinShots({{"alone", 6.2, aloneShot}});
  f.captions = {{"No, I'm", 0.1, 0.55}, {"completely", 0.55, 1.05}, {"alone", 1.05, 1.5}, {"out here.", 1.5, 2.15},
                {"It's", 2.4, 2.65}, {"perfectly", 2.65, 3.05}, {"quiet.", 3.05, 3.55}, {"Just me.", 3.75, 4.55}};
  return f;
}
