#include "types.h"
#include "ee.h"
extern "C" {
int func_00239450();
void func_002394A0();
void func_0024F8D0() {
    int flag = func_00239450();
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile u32, 0x1000B000) = 0;
    EE_REGISTER(volatile u32, 0x1000B400) = 0;
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) & 0xFFFEFFFF;
    if (flag != 0) {
        func_002394A0();
    }
    EE_REGISTER(volatile u32, 0x1000B020) = 0;
    EE_REGISTER(volatile u32, 0x1000B420) = 0;
    EE_REGISTER(volatile u32, 0x10002010) = 0x40000000;
}
}
