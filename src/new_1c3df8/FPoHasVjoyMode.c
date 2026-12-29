#include "m2c_macros.h"

s32 GetPoVjoyMode();                                /* extern */

s32 FPoHasVjoyMode(void) {
    return ~GetPoVjoyMode() != 0;
}
