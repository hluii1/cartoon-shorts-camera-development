// The Pilot 01 close-up example (an unchanged copy): the whole silence, its stationary stretch, and its creeping close shot.
#include "pilot_closeup_copy.inc"
RK_SCENE(probe_old_closeup) {
  Film f = rk::scenes()["closeup_headroom"]();
  rig::still(f, {{2.4, 6.7}});
  rig::still(f, {{3.4, 6.0}});
  rig::still(f, {{6.0, 7.8}});
  return f;
}
