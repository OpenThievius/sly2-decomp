#include "m2c_macros.h"

extern s32 g_cpxfStack;

void PopXfStack(void *pv) {
    g_cpxfStack -= 1;
}
