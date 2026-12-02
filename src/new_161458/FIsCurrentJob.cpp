#include "m2c_macros.h"

#ifdef __mips__
extern s32 B_003E0F9C;
#else
#define B_003E0F9C (*(s32 *)&B_003DD490.pjobCurrent)
#endif
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {

s32 FIsCurrentJob(s32 arg0) {
    return B_003E0F9C == arg0;
}
}
