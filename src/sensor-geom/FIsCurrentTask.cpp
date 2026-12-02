#include "m2c_macros.h"

#ifdef __mips__
extern s32 B_003E0FA0;
#else
#define B_003E0FA0 (*(s32 *)&B_003DD490.ptaskCurrent)
#endif
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {

s32 FIsCurrentTask(s32 arg0) {
    return B_003E0FA0 == arg0;
}
}
