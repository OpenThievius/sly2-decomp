#include "sw.h"
extern SW g_sw;
extern "C" {
s32 IdCurrentLevel(void) {
    return g_sw.field_0x3C80;
}
}
