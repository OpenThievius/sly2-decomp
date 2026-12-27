#include "sw.h"
extern SW B_003DD490;
extern "C" {
s32 IdCurrentLevel(void) {
    return B_003DD490.field_0x3C80;
}
}
