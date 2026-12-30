// The Pilot 01 T4 scene (an unchanged copy) under the new stillness test. Silence: last word ends 3.0, next word 7.55.
#include "t4_comedy_copy.inc"
RK_SCENE(probe_t4) { Film f = rk::scenes()["comedy"](); rig::still(f, {{3.0, 7.55}}); return f; }
