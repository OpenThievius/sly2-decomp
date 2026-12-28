#include "m2c_macros.h"

s32 CompareSensorCandidate(f32 *arg0, f32 *arg1) {
    s32 var_v0;

    var_v0 = 1;
    if (*arg0 < *arg1) {
        var_v0 = -1;
    }
    return var_v0;
}
