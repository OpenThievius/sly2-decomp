#include "m2c_macros.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {

s32 PshdframesFromOid();                            /* extern */
#ifdef __mips__
extern s32 B_003E1590;
#else
#define B_003E1590 (*(s32 *)&B_003DD490.slShdframes)
#endif

s32 PshdframesOrFirst(void) {
    s32 var_v0;

    var_v0 = PshdframesFromOid();
    if (var_v0 == 0) {
        var_v0 = B_003E1590;
    }
    return var_v0;
}
}
