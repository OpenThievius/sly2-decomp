#include "types.h"
#include "sly2.h"
#include "lsg.h"
extern "C" {
s32 ClsgClipEdgeToCg(s32, s32, s32, s32, LSG *, s32);
s32 FClipEdgeToCg(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    LSG alsg[2];
    s32 clipped = ClsgClipEdgeToCg(arg0, arg1, arg2, 2, alsg, arg3 | 2);
    s32 result = 0;
    if (clipped == 0 || alsg[0].as[0] != 0.0f || alsg[0].as[1] != 1.0f) {
        result = 1;
    }
    return result;
}
}
