// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
#include "ee.h"
#include "interrupts.h"
extern "C" {

void func_0024B9F0(MPEGDEC *decoder, MPEGPICTURE *picture) {
    int passCount;
    unsigned int baseAddress;
    unsigned int sourceAddress = EE_PHYSICAL(picture->address);
    baseAddress = EE_PHYSICAL(decoder->imageBuffer);
    int blockBytes;
    int quadwordCount;
    int destinationStep;
    if (decoder->pictureStructure == 3 || decoder->strideSelect == 0) {
        int selector = decoder->strideSelect;
        blockBytes = picture->macroblockHeight * 0x180;
        quadwordCount = blockBytes >> 4;
        if (selector != 0)
            destinationStep = (selector >> 4) * 0x180;
        else
            destinationStep = blockBytes;
        passCount = 1;
    } else {
        destinationStep = (decoder->strideSelect >> 4) * 0xC0;
        blockBytes = (picture->macroblockHeight >> 1) * 0x180;
        passCount = 2;
        quadwordCount = blockBytes >> 4;
    }
    int pass;
    for (pass = 0; pass < passCount; pass++) {
        unsigned int destination = baseAddress;
        int index;
        for (index = 0; index < picture->macroblockWidth; index++) {
            int busy = func_00239450();
            EE_REGISTER(volatile unsigned int, 0x1000D480) = 0;
            EE_REGISTER(volatile unsigned int, 0x1000D410) = sourceAddress;
            EE_REGISTER(volatile unsigned int, 0x1000D420) = quadwordCount;
            EE_REGISTER(volatile unsigned int, 0x1000D400) = 0x101;
            if (busy != 0)
                func_002394A0();
            while (EE_REGISTER(volatile unsigned int, 0x1000D400) & 0x100) {
            }
            busy = func_00239450();
            EE_REGISTER(volatile unsigned int, 0x1000D080) = 0;
            EE_REGISTER(volatile unsigned int, 0x1000D010) = destination;
            EE_REGISTER(volatile unsigned int, 0x1000D020) = quadwordCount;
            EE_REGISTER(volatile unsigned int, 0x1000D000) = 0x100;
            if (busy != 0)
                func_002394A0();
            while (EE_REGISTER(volatile unsigned int, 0x1000D000) & 0x100) {
            }
            while (EE_REGISTER(volatile unsigned int, 0x1000D020) != 0) {
            }
            destination += destinationStep;
            sourceAddress += blockBytes;
        }
        baseAddress += decoder->strideStep * 0xC0;
    }
}
}
