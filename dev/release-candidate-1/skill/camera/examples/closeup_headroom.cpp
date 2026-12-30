// Close-up headroom: the comedy hold with a motionless close face (19 % above the hair, 17-21 accepted).
// Comedy hold: Max brags. The camera drifts over to find Gus, who has heard it all, and then does not move.
// The silence runs from his last word (2.4 s) to his next one (6.7 s). The camera has arrived before it starts and does
// not change until it ends; the one cut, to the close face, falls on the next word. It has no fixed maximum length.
#if __has_include("camera_rig.h")
#include "camera_rig.h"
#else
#include "../camera_rig.h"
#endif
using namespace rk;

namespace {
const vec3 MAX{0.3, WALK_Y, 7.8}, GUS{-0.72, WALK_Y, 7.85};           // close together for big heads; Gus is on the right of the picture

struct Stage { std::shared_ptr<World> w; std::shared_ptr<Actor> max, gus; };
Stage stage() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city"});
  w->add(cityStreet());
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = MAX, .base = PI})); w->add(max->node);
  auto gus = w->keep(std::make_shared<Actor>("gus", ActorOpt{.at = GUS, .base = PI})); w->add(gus->node);
  w->nearShadow = {{-0.4, 0.5, 7.6}, 10};
  return {w, max, gus};
}

std::shared_ptr<World> takeShot() {
  auto s = stage(); auto w = s.w; auto max = s.max, gus = s.gus;
  max->key({.t = 0, .dur = 0, .face = "happy", .pose = "handOnHip", .talk = "happy"});
  max->key({.t = 2.4, .dur = 0.1, .talk = "off"});                                    // he finishes, pleased
  max->key({.t = 4.35, .dur = 0.08, .face = "notice", .gaze = vec2{0.95, 0}});          // feels the stare
  max->key({.t = 4.5, .dur = 0.2, .ease = "back", .yaw = 0.7});
  max->key({.t = 5.1, .dur = 0.1, .face = "nervous", .pose = "relaxed", .sweat = 1});
  max->blink({1.1, 5.07, 6.05});
  max->live(*w);
  gus->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.9, 0}, .yaw = -0.45});
  gus->blink({3.9});                                                                   // one slow blink in the silence
  gus->live(*w);

  w->camera = [](double t, Camera& c) {
    // Stay on the brag, slide out to the two of them while he is still talking, then hold completely still.
    c.pos = rig::glide({{0, {0.55, 1.3, 6.02}}, {1.0, {0.535, 1.3, 6.05}}, {2.3, {-0.2, 1.3, 5.22}}, {6.7, {-0.2, 1.3, 5.22}}}, t);
    c.lookAt(rig::glide({{0, {0.42, 1.12, 7.8}}, {1.0, {0.42, 1.12, 7.8}}, {2.3, {-0.2, 1.08, 7.8}}, {6.7, {-0.2, 1.08, 7.8}}}, t));
    c.fov = 66;
  };
  rig::check(*w, 6.7, {.subjects = {{"max", [=](double t) { return rig::head(*max, t); }},
                                    {"gus", [=](double t) { return rig::head(*gus, t); }, 2.3}}}, "take");
  return w;
}

std::shared_ptr<World> faceShot() {
  auto s = stage(); auto w = s.w; auto max = s.max, gus = s.gus;
  gus->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.9, 0}, .yaw = -0.45}); gus->blink({9}); gus->live(*w);
  max->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .gaze = vec2{0, 0}, .yaw = 0, .talk = "happy"});   // ...and carries on
  max->blink({0.66});
  max->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.45, 1.46, 6.25}, .look = vec3{0.3, 1.45, 7.8}, .fov = 66}});
  rig::check(*w, 1.1, {.subjects = {{"max", [=](double t) { return rig::head(*max, t); }}}}, "face");
  rig::closeup(*w, 0, 1.1, [=](double t) { return rig::head(*max, t); }, rig::hairAbove("max"), "face");
  return w;
}
}  // namespace

RK_SCENE(closeup_headroom) {
  Film f = joinShots({{"take", 6.7, takeShot}, {"face", 1.1, faceShot}});
  rig::still(f, {{2.4, 6.7}});
  return f;
}
