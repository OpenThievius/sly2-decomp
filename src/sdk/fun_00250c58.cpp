// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
#include "ee.h"
extern "C" {
int func_0024B6E8(MPEGHANDLE *); /* returns 1, which nobody here reads */
void func_0024F8D0(void);
void func_0024F970(MPEGDEC *, int);
void func_0024FA38(MPEGDEC *, const char *);
void func_00250A38(MPEGDEC *, int);
int func_00250E98(MPEGDEC *, int);
void func_00252358(MPEGDEC *);

static inline int SyncDisplay(MPEGDEC *decoder)
{
    int ok;
    int value;
    s64 wide;
    ok = 1;
    func_00252358(decoder);
    func_00252358(decoder);
    if (EE_REGISTER(volatile int, 0x1000B020) != 0 && (EE_REGISTER(volatile int, 0x10002010) & 0x4000) == 0) {
        for (;;) {
            if (EE_REGISTER(volatile int, 0x1000B420) == 0 && (EE_REGISTER(volatile int, 0x1000B400) & 0x100) == 0) {
                func_0024B6E8(decoder->handle);
            }
            if (decoder->field_0x878 != 0) {
                func_0024F8D0();
                return 0;
            }
            if (EE_REGISTER(volatile int, 0x1000B020) == 0) {
                break;
            }
            if (EE_REGISTER(volatile int, 0x10002010) & 0x4000) {
                break;
            }
        }
    }
    value = EE_REGISTER(volatile int, 0x10002020);
    wide = EE_REGISTER(volatile s64, 0x10002030);
    decoder->topBits = (int)wide;
    if (wide < 0) {
        int low = value & 0x1F;
        decoder->bitsAvailable = low != 0 ? 0x20 - low : 0;
    } else {
        decoder->bitsAvailable = 0x20;
    }
    if (EE_REGISTER(volatile int, 0x10002010) & 0x4000) {
        func_0024F970(decoder, value);
        ok = 0;
    }
    return ok;
}

int func_00250C58(MPEGDEC *decoder)
{
    int status;
    int sectors;
    int result;
    decoder->bufferIndex = 0;
    sectors = decoder->width * decoder->height;
    decoder->field_0x824 = 0;
    if (decoder->pictureStructure != 3) {
        sectors >>= 1;
    }
    for (;;) {
        status = func_00250E98(decoder, sectors);
        if (status == 1) {
            continue;
        }
        if (status == 3) {
            continue;
        }
        break;
    }
    result = SyncDisplay(decoder);
finish:
    if (result == 0) {
        if (decoder->field_0x878 != 0) {
            return 4;
        }
        status = 2;
    }
    while ((EE_REGISTER(volatile unsigned int, 0x1000D400) >> 8) & 1) {
    }
    if (status == 0) {
        func_00250A38(decoder, decoder->bufferIndex == 0);
    }
    if ((unsigned int)(status - 1) < 2) {
        func_0024FA38(decoder, "= Skip to the next picture =");
    }
    return status == 0;
}
}
