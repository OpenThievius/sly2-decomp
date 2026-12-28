/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
#include "ee.h"
void _Error(MPEGDEC *, const char *);
int GetIpuBits(MPEGDEC *, int);
void func_00254488(MPEGDEC *);
void _quantMatrixExtension(MPEGDEC *decoder) {
    decoder->loadIntraQuantizerMatrix = GetIpuBits(decoder, 1);
    if (decoder->loadIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        EE_REGISTER(volatile u32, 0x10002000) = 0x50000000;
        decoder->commandState = 0x50000000;
        decoder->commandPending = 1;
        func_00254488(decoder);
    }
    decoder->loadNonIntraQuantizerMatrix = GetIpuBits(decoder, 1);
    if (decoder->loadNonIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        EE_REGISTER(volatile u32, 0x10002000) = 0x58000000;
        decoder->commandState = 0x50000000;
        decoder->commandPending = 1;
        func_00254488(decoder);
    }
    if (GetIpuBits(decoder, 1) != 0) {
        _Error(decoder, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (GetIpuBits(decoder, 1) != 0) {
        _Error(decoder, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}
