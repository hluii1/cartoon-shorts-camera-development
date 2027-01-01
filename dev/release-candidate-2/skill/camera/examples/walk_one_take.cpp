// Walking one-take: Max strolls, notices something overhead, reacts, deflates. One world, one camera, no cut.
#if __has_include("camera_rig.h")
#include "camera_rig.h"
#else
#include "../camera_rig.h"
#endif
using namespace rk;

namespace {
constexpr double Z = -6.9;                                          // square-side pavement (reference/directing.md)

std::shared_ptr<World> takeShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->add(parked({{-9, 0, 4.35, 0, "#d8d4cc", "van"}, {4, 0, 4.35, 0, "#8a1a26", "estate"}}));

  auto a = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {-5.6, WALK_Y, Z}, .base = PI / 2})); w->add(a->node);
  a->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.001, .dur = 4.0, .ease = "linear", .at = vec3{-1.2, WALK_Y, Z}, .walk = 1});       // beat 1: stroll
  a->key({.t = 4.3, .dur = 0.08, .face = "spot", .gaze = vec2{0.2, -0.95}});                        // beat 2: notice
  a->key({.t = 4.4, .dur = 0.18, .ease = "back", .pitch = -0.35, .tilt = -3});
  a->key({.t = 5.25, .dur = 0.06, .face = "shock", .pop = 1});                                      // beat 3: react
  a->key({.t = 5.35, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = -5});
  a->key({.t = 6.5, .dur = 0.2, .face = "nervous", .pose = "slump", .gaze = vec2{0.7, 0}, .pitch = 0, .lean = 0, .sweat = 1});  // beat 4
  a->blink({5.22, 6.48});
  a->live(*w);

  w->camera = [=](double t, Camera& c) {
    // Offsets from his feet. It backs ahead of him, closes in, lands as he reacts (4.3), then holds completely still.
    vec3 off  = rig::glide({{0, {2.7, 1.33, 1.35}}, {3.6, {2.4, 1.33, 1.45}}, {4.3, {1.7, 1.38, 1.05}}, {8, {1.7, 1.38, 1.05}}}, t);
    vec3 look = rig::glide({{0, {0.1, 1.2, 0}}, {3.6, {0, 1.2, 0}}, {4.3, {0, 1.3, 0}}, {8, {0, 1.3, 0}}}, t);
    vec3 at = rig::feet(*a, std::min(t, 4.3));                       // stop following once he reacts
    c.pos = at + off; c.lookAt(at + look); c.fov = 70;
  };
  w->tick([=](double t, World& q) { q.nearShadow = {rig::feet(*a, t) + vec3{0, 0.4, 0}, 12}; });   // shadows go along

  rig::check(*w, 8, {.subjects = {{"max", [=](double t) { return rig::head(*a, t); }}},
                     .boxes = {{{-8.8, 0, -7.15}, {-8.2, 3, -6.55}, "tree"}, {{5.45, 0, -6.25}, {5.75, 7, -5.95}, "lamp"}}}, "take");
  return w;
}
}  // namespace

RK_SCENE(walk_one_take) {
  Film f = joinShots({{"take", 8.0, takeShot}});
  rig::still(f, {{4.3, 8.0}});                                       // silent reaction
  return f;
}
