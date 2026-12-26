#include "types.h"
#include "ee.h"
#include "gsenv.h"
extern "C" {
GsCrtState *func_002405F0();
void sceGsPutDispEnv(DISPENV *disp) {
    if (func_002405F0()->revision == 1) {
        EE_REGISTER(volatile u64, 0x12000000) = disp->pmodeValue;
        EE_REGISTER(volatile u64, 0x12000070) = disp->dispfbValue;
        EE_REGISTER(volatile u64, 0x12000080) = disp->displayValue;
        EE_REGISTER(volatile u64, 0x120000C0) = disp->bgcolor;
    } else {
        EE_REGISTER(volatile u64, 0x12000000) = disp->pmodeValue;
        EE_REGISTER(volatile u64, 0x12000020) = disp->smode2;
        EE_REGISTER(volatile u64, 0x12000090) = disp->dispfbValue;
        EE_REGISTER(volatile u64, 0x120000A0) = disp->displayValue;
        EE_REGISTER(volatile u64, 0x120000E0) = disp->bgcolor;
    }
}
}
