// Cinematic reveal: close on a very pleased Ivy, then one pull back and rise shows the pigeons all round her.
#if __has_include("camera_rig.h")
#include "camera_rig.h"
#else
#include "../camera_rig.h"
#endif
using namespace rk;

namespace {
std::shared_ptr<World> takeShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());

  const vec3 home{-0.9, WALK_Y, 7.8};                                // free stretch by the bakery
  auto a = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = home, .base = PI})); w->add(a->node);
  a->key({.t = 0, .dur = 0, .face = "content", .pose = "handOnHip"});
  a->key({.t = 3.6, .dur = 0.08, .face = "spot", .gaze = vec2{-0.5, 0.9}});       // only now does she see them
  a->key({.t = 3.72, .dur = 0.18, .ease = "back", .pitch = 0.25, .tilt = 4});
  a->key({.t = 4.35, .dur = 0.06, .face = "shock", .pop = 1});
  a->blink({1.4, 4.32});
  a->live(*w);

  auto birds = std::make_shared<Pigeons>(pigeons({
      home + vec3{-0.75, 0, -0.3}, home + vec3{-0.45, 0, -0.75}, home + vec3{0.1, 0, -0.95}, home + vec3{0.55, 0, -0.6},
      home + vec3{0.85, 0, -0.15}, home + vec3{-0.95, 0, 0.25}, home + vec3{0.45, 0, -1.3}, home + vec3{-0.2, 0, -1.45},
      home + vec3{0.95, 0, -0.95}, home + vec3{-0.9, 0, -1.05}}, 3));
  w->add(birds->node);
  w->tick([=](double t, World&) { birds->put(t); });
  w->nearShadow = {home + vec3{0, 0.5, -0.5}, 10};

  w->camera = [](double t, Camera& c) {
    // Rest on the face, travel in one move, rest on the joke, then settle back in on her.
    c.pos = rig::glide({{0, {-0.57, 1.45, 6.05}}, {1.2, {-0.58, 1.45, 5.98}}, {3.4, {0.15, 2.2, 4.0}}, {4.4, {0.16, 2.2, 3.97}}, {6, {0.05, 1.95, 4.7}}}, t);
    c.lookAt(rig::glide({{0, {-0.9, 1.45, 7.8}}, {1.2, {-0.9, 1.45, 7.8}}, {3.4, {-0.9, 0.85, 7.5}}, {4.4, {-0.9, 0.85, 7.5}}, {6, {-0.9, 1.0, 7.6}}}, t));
    c.fov = 68;
  };

  rig::check(*w, 6, {.subjects = {{"ivy", [=](double t) { return rig::head(*a, t); }}},
                     .boxes = {{{-12, 0, 9.65}, {16, 6, 10.5}, "shop fronts"}}}, "take");
  return w;
}
}  // namespace

RK_SCENE(reveal) { return joinShots({{"take", 6.0, takeShot}}); }
