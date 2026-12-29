// "How old am I?"  Ivy asks, Max is sure, Ivy looks. The silence is the joke.
// One take: the two of them, her stare, his slow understanding, the two of them again.
#include "kit.h"
#include "camera_rig.h"
using namespace rk;

namespace {
const vec3 IVY{-0.22, WALK_Y, 7.75}, MAX{-1.48, WALK_Y, 7.75};       // Ivy on the left of the picture, Max on the right

std::shared_ptr<World> guessShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city"});
  w->add(cityStreet());
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = IVY, .base = PI + 0.8})); w->add(ivy->node);
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = MAX, .base = PI - 0.8})); w->add(max->node);

  // Ivy: bright question, waits, the smile goes, and then nothing at all
  ivy->key({.t = 0, .dur = 0, .face = "happy", .pose = "handOnHip", .gaze = vec2{0.85, 0}, .yaw = 0.5, .tilt = 7, .talk = "happy"});
  ivy->key({.t = 0.75, .dur = 0.16, .ease = "back", .tilt = -5, .pop = 0.5});
  ivy->key({.t = 1.4, .dur = 0.1, .face = "cheerful", .talk = "off"});
  ivy->key({.t = 3.12, .dur = 0.06, .face = "deadpan", .gaze = vec2{0.95, 0}});   // the smile is gone
  ivy->key({.t = 3.25, .dur = 0.3, .pose = "relaxed", .tilt = 0});
  ivy->blink({0.95, 3.08, 8.25});

  // Max: thinks, is certain, is proud, finds out
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.85, 0}, .yaw = -0.45});
  max->key({.t = 1.25, .dur = 0.08, .face = "suspicious", .gaze = vec2{0.3, -0.9}});          // sizes it up
  max->key({.t = 1.33, .dur = 0.22, .ease = "back", .pose = "think", .yaw = -0.2, .tilt = 6});
  max->key({.t = 2.2, .dur = 0.08, .face = "grin", .gaze = vec2{-0.9, 0}});                     // got it
  max->key({.t = 2.27, .dur = 0.18, .ease = "back", .pose = "point", .yaw = -0.45, .pitch = -0.2, .tilt = -7, .talk = "happy", .pop = 1});
  max->key({.t = 3.0, .dur = 0.1, .face = "content", .talk = "off"});                           // eyes shut, very pleased
  max->key({.t = 3.3, .dur = 0.25, .pose = "hipsHands"});
  max->key({.t = 5.55, .dur = 0.1, .face = "grin", .gaze = vec2{-0.95, 0}});                    // opens them: she is still looking
  max->key({.t = 6.1, .dur = 0.12, .face = "glance", .gaze = vec2{-0.95, 0}, .pitch = 0, .tilt = 0});
  max->key({.t = 6.45, .dur = 0.3, .pose = "relaxed"});                                         // the hands come down
  max->key({.t = 6.55, .dur = 0.06, .gaze = vec2{0.7, 0.3}});                                   // eyes away...
  max->key({.t = 6.85, .dur = 0.06, .gaze = vec2{-0.95, 0}});                                   // ...and back
  max->key({.t = 7.02, .dur = 0.08, .face = "nervous", .sweat = 1, .pop = 0.6});
  max->key({.t = 7.55, .dur = 0.08, .face = "nervousPeak", .talk = "worried"});
  max->key({.t = 7.6, .dur = 0.18, .ease = "back", .pose = "shrug", .yaw = -0.55, .tilt = 6});
  max->key({.t = 8.3, .dur = 0.16, .ease = "back", .pose = "armsUp", .tilt = -6, .pop = 0.8});
  max->key({.t = 8.9, .dur = 0.1, .face = "nervous", .talk = "off"});
  max->key({.t = 9.0, .dur = 0.3, .pose = "slump", .tilt = 3, .shake = 1});
  max->blink({0.6, 2.16, 2.98, 5.5, 6.08, 6.99});

  ivy->live(*w); max->live(*w);
  w->nearShadow = {{-0.85, 0.5, 7.5}, 10};

  w->camera = [](double t, Camera& c) {
    // two of them | her stare, still | across to him before he opens his eyes | a slow push | back out for the take-back
    c.pos = rig::glide({{0.0, {-0.66, 1.36, 4.58}}, {3.15, {-0.68, 1.36, 4.68}},
                        {3.95, {-0.02, 1.44, 6.22}}, {4.85, {-0.02, 1.44, 6.22}},
                        {5.5, {-1.28, 1.44, 5.8}}, {7.1, {-1.38, 1.46, 6.2}},
                        {7.7, {-0.78, 1.36, 4.62}}, {9.6, {-0.8, 1.36, 4.68}}}, t);
    c.lookAt(rig::glide({{0.0, {-0.85, 1.27, 7.75}}, {3.15, {-0.85, 1.27, 7.75}},
                         {3.95, {-0.25, 1.42, 7.75}}, {4.85, {-0.25, 1.42, 7.75}},
                         {5.5, {-1.45, 1.45, 7.75}}, {7.1, {-1.45, 1.47, 7.75}},
                         {7.7, {-0.85, 1.27, 7.75}}, {9.6, {-0.85, 1.27, 7.75}}}, t));
    c.fov = 66;
  };
  rig::check(*w, 9.4, {.subjects = {{"ivy", [=](double t) { return rig::head(*ivy, t); }, 0, 3.1},
                                    {"max", [=](double t) { return rig::head(*max, t); }, 0, 3.1},
                                    {"ivy", [=](double t) { return rig::head(*ivy, t); }, 3.95, 4.85},
                                    {"max", [=](double t) { return rig::head(*max, t); }, 5.5, 7.1},
                                    {"ivy", [=](double t) { return rig::head(*ivy, t); }, 7.7, 9.4},
                                    {"max", [=](double t) { return rig::head(*max, t); }, 7.7, 9.4}}}, "guess");
  return w;
}
}  // namespace

RK_SCENE(comedy) {
  Film f = joinShots({{"guess", 9.4, guessShot}});
  f.captions = {{"GUESS HOW", 0.05, 0.7}, {"OLD I AM!", 0.7, 1.5},
                {"FORTY-SIX.", 2.3, 3.15},
                // silence
                {"I MEANT", 7.55, 7.95}, {"THIRTY!", 7.95, 8.35}, {"...TWELVE?", 8.35, 9.1}};
  return f;
}
