// "Guess how old I am." One take on the pavement by the bakery. No voice, no sound: captions carry the words,
// and while Ivy says nothing there are none.
#include "kit.h"
using namespace rk;

namespace {
std::shared_ptr<World> takeShot() {
  auto w = std::make_shared<World>("taxiDay");
  w->sun({0.6, 0.55, -0.65});
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(cityStreet());
  w->add(parked({{-10, 0, 4.35, 0, "#1f4fa8", "sedan"}, {8, 0, 4.35, 0, "#2c8a86", "estate"}}));
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {0.1, WALK_Y, 7.3}, .base = PI + 0.9}));   // picture left
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {-1.4, WALK_Y, 7.3}, .base = PI - 0.9}));   // picture right
  w->add(ivy->node); w->add(max->node);

  // ---- Ivy asks, waits, and then only looks
  ivy->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "handOnHip", .gaze = vec2{0.7, 0}, .yaw = 0.5, .tilt = 4, .talk = "happy"});
  ivy->key({.t = 0.7, .dur = 0.18, .tilt = -5, .pop = 0.4});
  ivy->key({.t = 1.4, .dur = 0.12, .face = "content", .tilt = 6, .talk = "off"});
  ivy->key({.t = 1.75, .dur = 0.1, .face = "cheerful"});                                   // eager
  ivy->key({.t = 4.2, .dur = 0.07, .face = "deadpan", .gaze = vec2{0.75, 0}});            // the smile is gone
  ivy->key({.t = 4.3, .dur = 0.3, .pose = "relaxed", .yaw = 0.5, .tilt = 0});
  ivy->key({.t = 9.0, .dur = 0.2, .browR = 30});                                           // one eyebrow, nothing else
  ivy->blink({0.9, 4.15, 5.05, 5.17, 8.2});

  // ---- Max guesses, waits for applause, works it out, takes it back
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.7, 0}, .yaw = -0.5});
  max->key({.t = 0.85, .dur = 0.18, .face = "suspicious", .pose = "think", .gaze = vec2{0.3, -0.8}, .pitch = -0.15, .tilt = -5});
  max->key({.t = 1.75, .dur = 0.08, .face = "grin", .gaze = vec2{-0.8, 0}, .pitch = 0, .pop = 0.7});
  max->key({.t = 1.85, .dur = 0.2, .ease = "back", .pose = "point", .tilt = 4});
  max->key({.t = 2.15, .dur = 0.08, .face = "talk", .talk = "happy"});
  max->key({.t = 2.85, .dur = 0.1, .face = "smug", .talk = "off"});
  max->key({.t = 2.95, .dur = 0.25, .pose = "handOnHip", .tilt = -6, .pitch = -0.12});     // very pleased with himself
  // he is still pleased when the camera comes back
  max->key({.t = 6.15, .dur = 0.08, .face = "content", .gaze = vec2{-0.9, 0}, .pitch = 0, .tilt = 0});
  max->key({.t = 6.55, .dur = 0.08, .face = "spot", .yaw = -0.5});                          // oh
  max->key({.t = 6.62, .dur = 0.3, .pose = "relaxed"});
  max->key({.t = 7.0, .dur = 0.07, .face = "nervous", .gaze = vec2{0.7, 0.3}, .sweat = 1, .pop = 0.5});
  max->key({.t = 7.3, .dur = 0.07, .face = "nervousPeak", .gaze = vec2{-0.8, 0}, .shake = 0.8});
  max->key({.t = 7.6, .dur = 0.14, .ease = "back", .face = "panic", .pose = "shrug", .tilt = 6, .shake = 0.4, .talk = "worried", .pop = 0.8});
  max->key({.t = 8.3, .dur = 0.1, .face = "nervous", .talk = "off"});
  max->key({.t = 8.55, .dur = 0.1, .pose = "shrug", .tilt = -7, .talk = "worried"});
  max->key({.t = 9.05, .dur = 0.1, .face = "nervousPeak", .talk = "off", .shake = 1});
  max->key({.t = 9.15, .dur = 0.3, .pose = "slump"});
  max->blink({0.4, 1.7, 3.3, 6.12, 6.5, 7.27});

  ivy->live(*w); max->live(*w);
  w->nearShadow = {{-0.65, 0.5, 7}, 12};
  const vec3 both{-0.65, 1.2, 7.3}, onMax{-1.33, 1.27, 7.3}, onIvy{0.07, 1.38, 7.3};
  w->camera = cameraPath({
      {.t = 0, .p = {-0.4, 1.4, 3.75}, .look = both, .fov = 68, .creep = 0.14},
      {.t = 2.1, .p = {-0.8, 1.45, 5.45}, .look = onMax, .fov = 68, .move = 0.8, .creep = 0.07, .ease = "soft"},
      {.t = 3.85, .p = {-0.35, 1.45, 5.75}, .look = onIvy, .fov = 67, .move = 0.65, .creep = 0.24, .ease = "soft"},       // the long look
      {.t = 6.1, .p = {-0.85, 1.45, 5.45}, .look = onMax, .fov = 68, .move = 0.55, .creep = 0.1, .ease = "soft"},
      {.t = 8.0, .p = {-0.9, 1.4, 3.85}, .look = both, .fov = 68, .move = 0.6, .creep = 0.08, .ease = "soft"}});
  return w;
}
}  // namespace

RK_SCENE(comedy) {
  Film f = joinShots({{"take", 9.6, takeShot}});
  f.captions = {{"Guess how", 0.15, 0.7}, {"old I am.", 0.7, 1.45},
                {"Forty-six.", 2.15, 3.1},
                {"Twenty-five!", 7.6, 8.4}, {"Nineteen?", 8.55, 9.2}};
  return f;
}
