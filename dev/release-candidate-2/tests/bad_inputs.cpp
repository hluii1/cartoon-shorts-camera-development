// Feeds the helpers bad and good values. Each case prints one line: "case ok" or "case FAILED". (The word "error" makes the line show.)
#include "kit.h"
#include "camera_rig.h"
#include <limits>
using namespace rk;

namespace {
const double NOPE = std::numeric_limits<double>::quiet_NaN(), INF = std::numeric_limits<double>::infinity();
void say(const char* name, bool ok) { std::fprintf(stderr, "error-test %s: %s\n", name, ok ? "ok" : "FAILED"); }
void throws(const char* name, const std::vector<rig::CamKey>& k, double t) {
  bool threw = false; try { rig::glide(k, t); } catch (const std::runtime_error&) { threw = true; } say(name, threw);
}
std::shared_ptr<World> world(std::function<void(double, Camera&)> cam) { auto w = std::make_shared<World>("cityDay"); w->camera = cam; return w; }
void still_cam(double, Camera& c) { c.pos = {0, 1.4, 4}; c.lookAt({0, 1.3, 0}); c.fov = 60; }
int checked(std::function<void(double, Camera&)> cam, rig::Check c, double length = 1) { auto w = world(cam); return rig::check(*w, length, c, "t"); }
rig::Check subject(vec3 p, double step = 0.1) { rig::Check c; c.subjects = {{"x", [p](double) { return p; }}}; c.step = step; return c; }
int stillness(std::function<void(double, Camera&)> cam) {
  Film f = joinShots({{"a", 2.0, [cam] { return world(cam); }}}, "no_timing.txt"); return rig::still(f, {{0.5, 1.5}});
}

void run() {
  const vec3 v{0, 0, 0};
  throws("glide no keys", {}, 0);
  throws("glide equal key times", {{1, v}, {1, v}}, 0);
  throws("glide reversed keys", {{2, v}, {1, v}}, 0);
  throws("glide NaN time, single key", {{NOPE, v}}, 0);
  throws("glide NaN value, single key", {{0, {NOPE, 0, 0}}}, 0);
  throws("glide NaN value, second key", {{0, v}, {1, {0, NOPE, 0}}}, 0.5);
  throws("glide infinite value", {{0, v}, {1, {0, 0, INF}}}, 0.5);
  throws("glide infinite time", {{0, v}, {INF, v}}, 0.5);
  throws("glide NaN query", {{0, v}, {1, v}}, NOPE);
  throws("glide infinite query", {{0, v}, {1, v}}, INF);
  say("glide good keys", rig::glide({{0, v}, {1, {2, 0, 0}}}, 0.5).x == 1.0);

  const vec3 ok{0, 1.3, 0};
  say("check good scene is quiet", checked(still_cam, subject(ok)) == 0);
  say("check NaN camera position", checked([](double, Camera& c) { still_cam(0, c); c.pos.x = NOPE; }, subject(ok)) > 0);
  say("check NaN aim", checked([](double, Camera& c) { still_cam(0, c); c.lookAt({NOPE, 1, 0}); }, subject(ok)) > 0);
  say("check infinite field of view", checked([](double, Camera& c) { still_cam(0, c); c.fov = INF; }, subject(ok)) > 0);
  say("check NaN head position", checked(still_cam, subject({NOPE, 0, 0})) > 0);
  say("check step 0", checked(still_cam, subject(ok, 0)) > 0);
  say("check step negative", checked(still_cam, subject(ok, -0.1)) > 0);
  say("check step NaN", checked(still_cam, subject(ok, NOPE)) > 0);
  say("check step infinite", checked(still_cam, subject(ok, INF)) > 0);
  say("check NaN length", checked(still_cam, subject(ok), NOPE) > 0);
  // a camera turned away must still be reported when the step is unusable
  say("check step 0 still looks at the frames", checked([](double, Camera& c) { still_cam(0, c); c.lookAt({0, 1.3, 9}); }, subject(ok, 0)) >= 2);

  say("still: static camera passes", stillness(still_cam) == 0);
  say("still: creep fails", stillness([](double t, Camera& c) { still_cam(0, c); c.pos.z -= 0.01 * t; }) == 1);
  say("still: pan fails", stillness([](double t, Camera& c) { still_cam(0, c); c.lookAt({0.02 * t, 1.3, 0}); }) == 1);
  say("still: zoom fails", stillness([](double t, Camera& c) { still_cam(0, c); c.fov = 60 - t; }) == 1);
  say("still: roll fails", stillness([](double t, Camera& c) { still_cam(0, c); c.lookAt({0, 1.3, 0}, 0.02 * t); }) == 1);
  say("still: one-frame jump fails", stillness([](double t, Camera& c) { still_cam(0, c); if (std::abs(t - 1.0) < 0.001) c.pos.x = 0.1; }) == 1);
  say("still: NaN fails", stillness([](double, Camera& c) { still_cam(0, c); c.pos.x = NOPE; }) == 1);
  Film two = joinShots({{"a", 1.0, [] { return world(still_cam); }}, {"b", 1.0, [] { return world(still_cam); }}}, "no_timing.txt");
  say("still: cut between identical cameras fails", rig::still(two, {{0.5, 1.5}}) == 1);
  say("still: window ending on the cut passes", rig::still(two, {{0.5, 1.0}}) == 0);
  say("still: reversed window refused", rig::still(two, {{1.0, 0.5}}) == 1);
  say("still: window past the end refused", rig::still(two, {{0.5, 9.0}}) == 1);
  say("still: NaN window refused", rig::still(two, {{NOPE, 1.0}}) == 1);

  auto w = world(still_cam); auto head = [](double) { return vec3{0, 1.3, 0}; };
  say("closeup: no hair height", rig::closeup(*w, 0, 1, head, 0) == 1);
  say("closeup: NaN head", rig::closeup(*w, 0, 1, [](double) { return vec3{NOPE, 0, 0}; }, 0.3) == 1);
  say("closeup: head far too low is outside range", rig::closeup(*w, 0, 1, [](double) { return vec3{0, 0.2, 0}; }, 0.3) == 1);
}
}  // namespace

RK_SCENE(bad_inputs) { run(); return joinShots({{"a", 1.0, [] { return world(still_cam); }}}, "no_timing.txt"); }
