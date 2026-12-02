#include "blot.h"

extern "C" s32 func_002121C8(BLOT *arg0) {
    s32 var_v1;
    var_v1 = 0;
    if (arg0->blots < 2) {
        var_v1 = arg0->field_0x64 < 2;
    }
    return var_v1;
}
