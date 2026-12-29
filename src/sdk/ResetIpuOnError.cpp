// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "mpeg.h"
#include "mpegcallback.h"
#include "interrupts.h"

/* what DispatchMpegCallback hands to the callback it picks by the first word */
extern "C" {
extern const char RO_002AC4E0[]; /* "Error code detected(BDEC)" */
void _Error(MPEGDEC *, const char *);
int DispatchMpegCallback(MPEGHANDLE *, sceMpegCbData *);
void ResetIpuOnError(MPEGDEC *decoder)
{
    sceMpegCbData message;
    _Error(decoder, RO_002AC4E0);
    message.type = 2;
    DispatchMpegCallback(decoder->handle, &message);
    EE_REGISTER(volatile u32, 0x10002010) = 0x40000000;
    message.type = 3;
    DispatchMpegCallback(decoder->handle, &message);
    int flag = DIntr();
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile u32, 0x1000B000) = 0;
    EE_REGISTER(volatile u32, 0x1000F590) = EE_REGISTER(volatile u32, 0x1000F520) & 0xFFFEFFFF;
    if (flag != 0)
        EIntr();
    EE_REGISTER(volatile u32, 0x1000B020) = 0;
}
}
