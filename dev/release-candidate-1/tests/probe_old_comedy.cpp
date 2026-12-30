// The v2 comedy example (an unchanged copy) under the new rule.
#include "v2_comedy_copy.inc"
RK_SCENE(probe_old_comedy) { Film f = rk::scenes()["comedy_hold"](); rig::still(f, {{2.4, 6.7}}); return f; }
