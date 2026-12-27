#include "m2c_macros.h"

extern void *B_002DE254;

s32 FActiveCplcy(void *pcplcy) {
    return B_002DE254 == pcplcy;
}
