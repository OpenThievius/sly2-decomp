// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "mpeg.h"

/* what func_0024B670 hands to the callback it picks by the first word */
struct DecoderMessage {
    /* 0x0 */ int kind;
    u8 unknown_0x4[0x1C];
};
extern "C" {
extern const char RO_002AC4E0[]; /* "Error code detected(BDEC)" */
void func_0024FA38(MPEGDEC *, const char *);
int func_0024B670(MPEGHANDLE *, DecoderMessage *);
int func_00239450();
void func_002394A0();
void func_0024F970(MPEGDEC *decoder)
{
    DecoderMessage message;
    func_0024FA38(decoder, RO_002AC4E0);
    message.kind = 2;
    func_0024B670(decoder->handle, &message);
    EE_REGISTER(volatile u32, 0x10002010) = 0x40000000;
    message.kind = 3;
    func_0024B670(decoder->handle, &message);
    int flag = func_00239450();
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile u32, 0x1000B000) = 0;
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) & 0xFFFEFFFF;
    if (flag != 0)
        func_002394A0();
    EE_REGISTER(volatile u32, 0x1000B020) = 0;
}
}
