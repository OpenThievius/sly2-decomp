// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
extern "C" int GetIpuBits(MPEGDEC *, int);
extern "C" void _sequenceDisplayExtension(MPEGDEC *decoder)
{
    GetIpuBits(decoder, 3);
    if (GetIpuBits(decoder, 1) != 0) {
        GetIpuBits(decoder, 8);
        GetIpuBits(decoder, 8);
        decoder->field_0x154 = GetIpuBits(decoder, 8);
    }
    decoder->field_0x158 = GetIpuBits(decoder, 0xE);
    GetIpuBits(decoder, 1);
    decoder->field_0x15C = GetIpuBits(decoder, 0xE);
}
