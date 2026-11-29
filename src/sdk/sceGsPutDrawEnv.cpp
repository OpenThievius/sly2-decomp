#include "types.h"
#include "ee.h"
extern "C" {
int func_00236960(const char *, ...);
int sceGsPutDrawEnv(u64 *draw) {
    unsigned int count = 0;
    while (EE_REGISTER(volatile unsigned int, 0x1000A000) & 0x100) {
        if (count++ > 0x1000000) {
            func_00236960("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    EE_REGISTER(volatile unsigned int, 0x1000A020) = (int)(*draw & 0x7FFF) + 1;
    unsigned int address = (uptr)draw;
    if ((address & 0x70000000) == 0x70000000) {
        EE_REGISTER(volatile unsigned int, 0x1000A010) = (address & 0x0FFFFFFF) | 0x80000000;
    } else {
        EE_REGISTER(volatile unsigned int, 0x1000A010) = address & 0x0FFFFFFF;
    }
    EE_REGISTER(volatile unsigned int, 0x1000A000) = 0x101;
    return 0;
}
}
