#include "m2c_macros.h"

extern void *g_pcplcyActive;

s32 FActiveCplcy(void *pcplcy) {
    return g_pcplcyActive == pcplcy;
}
