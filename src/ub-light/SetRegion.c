#include "m2c_macros.h"

extern s32 g_ilanguageset;

void SetRegion(s32 arg0) {
    if (arg0 == -1) {
        g_ilanguageset = 0;
        return;
    }
    g_ilanguageset = arg0;
}
