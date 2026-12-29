// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
typedef struct MpegDecoder MpegDecoder;
extern void WaitIpuCommand(MpegDecoder *decoder);
void func_00252358(MpegDecoder *decoder) {
    if ((EE_REGISTER(volatile unsigned, 0x10002010) & 0x80004000) == 0x80000000) {
        WaitIpuCommand(decoder);
    }
}
