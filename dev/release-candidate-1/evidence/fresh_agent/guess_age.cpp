// "Guess my age." Ivy asks, Max is very sure, Ivy just looks. Silent; captions carry the words.
#include "camera_rig.h"
using namespace rk;

namespace {
const vec3 IVY{-0.36, WALK_Y, 7.6}, MAX{-1.46, WALK_Y, 7.6};   // looking toward +z: Ivy on the left of the picture, Max on the right

struct Stage { std::shared_ptr<World> w; std::shared_ptr<Actor> ivy, max; };
Stage stage() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->add(menuBoard({-0.93, WALK_Y, 9.3}, PI, "FRESH", "BUNS"));
  w->add(planter({-2.75, WALK_Y, 9.2}, 1.4, PI, 3));
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = IVY, .base = PI + 0.8})); w->add(ivy->node);
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = MAX, .base = PI - 0.8})); w->add(max->node);
  w->nearShadow = {{-0.9, 0.5, 7.4}, 10};
  return {w, ivy, max};
}

const vec3 WIDE_P{-0.68, 1.42, 4.82}, WIDE_L{-0.91, 1.35, 7.6};

void checkTwo(World& w, const Stage& s, double length, const char* name) {
  auto ivy = s.ivy, max = s.max;
  rig::check(w, length, {.subjects = {{"ivy", [=](double t) { return rig::head(*ivy, t); }},
                                      {"max", [=](double t) { return rig::head(*max, t); }}}}, name);
}

// ------------------------------------------------ take A: the question, the answer, the stare
std::shared_ptr<World> askShot() {
  auto s = stage(); auto w = s.w; auto ivy = s.ivy, max = s.max;
  // Ivy: bright, then nothing at all.
  ivy->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .gaze = vec2{0.8, 0}, .yaw = 0.3});
  ivy->key({.t = 0.12, .dur = 0.18, .ease = "back", .pose = "handOnHip", .tilt = 6, .talk = "happy"});
  ivy->key({.t = 1.15, .dur = 0.1, .face = "cheerful", .talk = "off"});
  ivy->key({.t = 2.98, .dur = 0.06, .face = "deadpan", .gaze = vec2{0.95, 0}});                      // behind the blink
  ivy->key({.t = 3.08, .dur = 0.45, .pose = "relaxed", .yaw = 0.5, .tilt = 0});
  ivy->blink({0.7, 2.95, 5.55});
  ivy->live(*w);
  // Max: thinks, is certain, waits for applause, and slowly gets it.
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.8, 0}, .yaw = -0.3});
  max->key({.t = 1.05, .dur = 0.18, .ease = "back", .face = "suspicious", .pose = "think", .gaze = vec2{-0.2, -0.9}, .pitch = -0.16});
  max->key({.t = 1.55, .dur = 0.14, .ease = "back", .face = "smug", .pose = "handOnHip", .gaze = vec2{-0.8, 0}, .pitch = -0.08, .tilt = -6, .talk = "calm"});
  max->key({.t = 2.08, .dur = 0.14, .ease = "back", .pose = "point", .lean = 3, .pop = 0.5});
  max->key({.t = 2.72, .dur = 0.1, .face = "grin", .talk = "off"});
  max->key({.t = 3.05, .dur = 0.3, .pose = "hipsHands", .lean = -3});                                 // very pleased with himself
  max->key({.t = 3.7, .dur = 0.12, .browL = 12, .browR = 12});                                       // "well? good, eh?"
  max->key({.t = 4.2, .dur = 0.1, .face = "content", .browL = 0, .browR = 0});
  max->key({.t = 4.32, .dur = 0.12, .face = "glance", .mouth = "smile", .gaze = vec2{-1, 0}});         // she is not smiling
  max->key({.t = 4.75, .dur = 0.35, .mouth = "flat", .yaw = -0.55, .tilt = 0, .lean = 0});
  max->key({.t = 5.2, .dur = 0.08, .face = "surprised", .pop = 0.8});                                // it lands
  max->key({.t = 5.3, .dur = 0.5, .pose = "relaxed", .pitch = 0.05});
  max->key({.t = 5.75, .dur = 0.12, .face = "nervous", .gaze = vec2{-0.9, 0.2}, .sweat = 1});
  max->key({.t = 5.85, .dur = 0.45, .pose = "slump"});
  max->blink({0.45, 3.45, 5.17, 6.0});
  max->live(*w);
  w->camera = [](double t, Camera& c) {
    // A small push while words are heard, finished before the silence. Then nothing moves.
    c.pos = rig::glide({{0, WIDE_P + vec3{0.08, 0, -0.22}}, {2.5, WIDE_P}}, t);
    c.lookAt(WIDE_L);
    c.fov = 66;
  };
  checkTwo(*w, s, 6.3, "ask");
  return w;
}

// ------------------------------------------------ take B: close, the take-back
std::shared_ptr<World> backShot() {
  auto s = stage(); auto w = s.w; auto ivy = s.ivy, max = s.max;
  ivy->node->visible = false;                                                                        // his close-up is his alone
  ivy->live(*w);
  max->key({.t = 0, .dur = 0, .face = "nervousPeak", .pose = "shrug", .gaze = vec2{-0.9, 0}, .yaw = -0.4, .sweat = 1, .talk = "worried"});
  max->key({.t = 0.62, .dur = 0.12, .ease = "back", .face = "laugh", .pose = "wave", .tilt = 7, .pop = 0.7});   // "twenty!"
  max->key({.t = 1.18, .dur = 0.1, .face = "panic", .pose = "shrug", .tilt = -5, .shake = 1});                  // "twelve?"
  max->key({.t = 1.72, .dur = 0.08, .talk = "off"});
  max->blink({0.59, 1.15});
  max->live(*w);
  w->camera = [](double t, Camera& c) {
    double k = t / 1.8;
    c.pos = vec3{-1.26, 1.48, 5.87 + 0.08 * k};
    c.lookAt({-1.42, 1.37, 7.6});
    c.fov = 66;
  };
  rig::check(*w, 1.8, {.subjects = {{"max", [=](double t) { return rig::head(*max, t); }}}}, "back");
  rig::closeup(*w, 0, 1.8, [=](double t) { return rig::head(*max, t); }, rig::hairAbove("max"), "back");
  return w;
}

// ------------------------------------------------ take C: she has not moved
std::shared_ptr<World> stareShot() {
  auto s = stage(); auto w = s.w; auto ivy = s.ivy, max = s.max;
  ivy->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.95, 0}, .yaw = 0.5});
  ivy->blink({0.5});
  ivy->live(*w);
  max->key({.t = 0, .dur = 0, .face = "nervousPeak", .pose = "shrug", .gaze = vec2{-0.95, 0}, .yaw = -0.45, .sweat = 1});
  max->key({.t = 0.72, .dur = 0.25, .face = "nervous", .pose = "slump", .gaze = vec2{-0.4, 0.8}, .pitch = 0.12});
  max->blink({0.7});
  max->live(*w);
  w->camera = [](double, Camera& c) { c.pos = WIDE_P; c.lookAt(WIDE_L); c.fov = 66; };
  checkTwo(*w, s, 1.1, "stare");
  return w;
}
}  // namespace

RK_SCENE(guess_age) {
  Film f = joinShots({{"ask", 6.3, askShot}, {"back", 1.8, backShot}, {"stare", 1.1, stareShot}});
  f.captions = {{"Guess", 0.15, 0.6}, {"my age.", 0.6, 1.2},
                {"Easy.", 1.55, 2.05}, {"Forty-six.", 2.05, 2.75},
                {"I mean", 6.3, 6.9}, {"twenty!", 6.9, 7.45}, {"Twelve?", 7.45, 8.1}};
  rig::still(f, {{2.75, 6.3}, {8.1, 9.2}});
  return f;
}
