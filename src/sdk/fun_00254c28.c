#include "types.h"
#include "ee.h"
int func_00239450();
void func_002394A0();
void func_00254C28(u32 arg0) {
    int enabled = func_00239450();
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile u32, 0x1000B400) = arg0;
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) & 0xFFFEFFFF;
    if (enabled != 0) {
        func_002394A0();
    }
}
