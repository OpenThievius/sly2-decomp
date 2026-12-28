#include "m2c_macros.h"

extern s32 B_004437A0;

void PopXfStack(void *pv) {
    B_004437A0 -= 1;
}
