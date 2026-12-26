#include "types.h"
#include "ee.h"
#include "mpeg.h"
extern s64 func_00251FC8(MPEGDEC *decoder);
extern void func_00252358(void);
void func_002522C0(MPEGDEC *decoder, u32 flags) {
    func_00252358();
    flags |= 0x40000000;
    EE_REGISTER(volatile u32, 0x10002000) = flags;
    flags &= 0xF0000000;
    decoder->commandState = flags;
    if (flags == 0x20000000 || flags == 0x30000000 || flags == 0x40000000)
        decoder->commandPending = 0;
    else
        decoder->commandPending = 1;
    decoder->topBits = (int)func_00251FC8(decoder);
    decoder->bitsAvailable = 0x20;
}
