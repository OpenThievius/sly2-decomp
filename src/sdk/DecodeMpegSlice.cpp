// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
#include "ee.h"
#include "sdk_api.h"
extern "C" {
struct MacroblockCounters_250E98 {
    int count;
    int remaining;
    int first;
    int second;
};
struct MacroblockScratch_250E98 {
    char head[0x20];
    char first[0x10];
    char second[0x10];
};
int func_0024B6E8(MPEGHANDLE *); /* returns 1, which nobody here reads */
void StopIpuDma(void);
void ResetIpuOnError(MPEGDEC *, int);
void _Error(MPEGDEC *, const char *);
int DecodeMpegMacroblock(MPEGDEC *, int, int, int, int, MacroblockScratch_250E98 *, char *, char *);
int _macroblockModes(MPEGDEC *, int *, int *, char *, MacroblockScratch_250E98 *, char *, char *);
int _macroblockAddressIncrement(MPEGDEC *);
unsigned PeekIpuBits(MPEGDEC *decoder, int count);
void func_00252358(MPEGDEC *);
int DecodeSkippedMacroblock(MPEGDEC *, MacroblockScratch_250E98 *, int *, char *, int *);
int DecodeSliceHeader(MPEGDEC *, int, int *, int *, MacroblockScratch_250E98 *);

int DecodeMpegSlice(MPEGDEC *decoder, int limit)
{
    MacroblockScratch_250E98 scratch;
    MacroblockCounters_250E98 state;
    char tail[0x10];
    int ok;
    int result;
    int value;
    s64 wide;
    int status;
    state.count = 0;
    state.remaining = 0;
    status = DecodeSliceHeader(decoder, limit, &state.count, &state.remaining, &scratch);
    if (status != 0) {
        return status;
    }
    decoder->field_0x12C = 0;
    for (;;) {
        if (state.count >= limit) {
            return 0;
        }
        ok = 1;
        decoder->buffers[decoder->bufferIndex].noCoefficients = 0;
        func_00252358(decoder);
        if (EE_REGISTER(volatile int, 0x1000B020) != 0 && (EE_REGISTER(volatile int, 0x10002010) & 0x4000) == 0) {
            for (;;) {
                if (EE_REGISTER(volatile int, 0x1000B420) == 0 && (EE_REGISTER(volatile int, 0x1000B400) & 0x100) == 0) {
                    func_0024B6E8(decoder->handle);
                }
                if (decoder->field_0x878 != 0) {
                    StopIpuDma();
                    result = 0;
                    goto check;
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
            ResetIpuOnError(decoder, value);
            ok = 0;
        }
        result = ok;
    check:
        if (result == 0) {
            return decoder->field_0x878 == 0 ? 2 : 4;
        }
        if (state.remaining == 0) {
            if (PeekIpuBits(decoder, 0x17) == 0 || decoder->field_0x12C != 0) {
                decoder->field_0x12C = 0;
                return 3;
            }
            state.remaining = _macroblockAddressIncrement(decoder);
            if (decoder->field_0x12C != 0) {
                decoder->field_0x12C = 0;
                return 1;
            }
        }
        if (state.count >= limit) {
            _Error(decoder, "Too many macroblocks in picture");
            return 2;
        }
        if (state.remaining == 1) {
            if (_macroblockModes(decoder, &state.first, &state.second, tail, &scratch, scratch.first, scratch.second) == 0) {
                decoder->field_0x12C = 0;
                return 1;
            }
        } else if (DecodeSkippedMacroblock(decoder, &scratch, &state.second, scratch.first, &state.first) == 0) {
            decoder->field_0x12C = 0;
            return 2;
        }
        if (DecodeMpegMacroblock(decoder, state.count, state.remaining, state.first, state.second, &scratch, scratch.first, scratch.second) == 0) {
            decoder->field_0x12C = 0;
            return 2;
        }
        if (state.count != 0) {
            func_00250A38(decoder, decoder->bufferIndex ^ 1);
        }
        state.count += 1;
        decoder->bufferIndex ^= 1;
        state.remaining -= 1;
        continue;
    }
}
}
