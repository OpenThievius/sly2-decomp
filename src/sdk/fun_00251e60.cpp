#include "types.h"
#include "ee.h"
#include "mpeg.h"
extern "C" {
int func_0024B6E8(void *);
void func_0024F8D0();
void func_00251E60(MPEGDEC *decoder) {
    int count = 0;
    while ((EE_REGISTER(volatile u32, 0x10002010) & 0x80004000) == 0x80000000) {
        u32 bitPosition = EE_REGISTER(volatile u32, 0x10002020);
        unsigned state = decoder->commandState;
        u32 fifo = ((bitPosition & 0xFF00) >> 1) + ((bitPosition & 0x30000) >> 9) - (bitPosition & 0x7F);
        if (state == 0x20000000 || state == 0x30000000 || state == 0x40000000) {
            if (fifo < 0x20 && EE_REGISTER(volatile u32, 0x1000B420) == 0) {
                func_0024B6E8(decoder->handle);
                count = 0;
                if (decoder->field_0x878 != 0) {
                    func_0024F8D0();
                    break;
                }
            }
        }
        if (count++ > 0x1388) {
            func_0024B6E8(decoder->handle);
            count = 0;
            if (decoder->field_0x878 != 0) {
                func_0024F8D0();
                break;
            }
        }
    }
    decoder->commandState = 0;
}
}
