// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
#include "mpegcallback.h"
#include "ee.h"
#include "interrupts.h"

/* what the channel 3 interrupt handler func_0024CB48 works from: it restarts the IPU colour conversion for the next macroblocks */
typedef struct ColorConversion {
    volatile int passesDone; // volatile-ok: the DMA interrupt handler func_0024CB48 (0x24CB48) advances it
    int error;
    int macroblocksLeft;
    u32 address;
    int passCount;
} ColorConversion;

int DispatchMpegCallback(MPEGHANDLE *handle, sceMpegCbData *message);
int AddDmacHandler_2(int channel, int (*handler)(int, void *), int next, void *argument);
int func_0024CB48(int channel, void *argument);
int func_00235248(int channel);
int DisableDmac(int channel);
int RemoveDmacHandler(int channel, int handlerId);
void _Error(MPEGDEC *decoder, const char *message);

/* starts DMA channel 3 (from the IPU) with interrupts off, and turns them back on only if they were on */
#define START_DMA_FROM_IPU(address, quadwordCount)                         \
    do {                                                                   \
        int interruptsWereEnabled = DIntr();                       \
        EE_REGISTER(volatile u32, 0x1000B010) = EE_PHYSICAL(address);      \
        EE_REGISTER(volatile u32, 0x1000B020) = (quadwordCount);           \
        EE_REGISTER(volatile u32, 0x1000B000) = 0x100;                     \
        if (interruptsWereEnabled != 0)                                    \
            EIntr();                                               \
    } while (0)

void ConvertColorInChunks(MPEGDEC *decoder, u32 outputAddress, int macroblockCount)
{
    sceMpegCbData message;
    ColorConversion conversion;
    int handlerId;
    conversion.passCount = macroblockCount / 0x3FF + 1;
    conversion.macroblocksLeft = macroblockCount;
    conversion.address = EE_PHYSICAL(outputAddress + 0xFFC00);
    conversion.error = 0;
    conversion.passesDone = 0;
    while (EE_REGISTER(volatile int, 0x10002010) < 0) {
    }
    handlerId = AddDmacHandler_2(3, func_0024CB48, 0, &conversion);
    EE_REGISTER(volatile int, 0x1000E010) = 8;
    func_00235248(3);
    START_DMA_FROM_IPU(outputAddress, 0xFFC0); // steered: the do-while(0) macro around the DMA start gives retail's register order; honest best 6
    EE_REGISTER(volatile int, 0x10002000) = 0x700003FF;
    message.type = 4;
    DispatchMpegCallback(decoder->handle, &message);
    while (conversion.passesDone < conversion.passCount) {
    }
    if (conversion.error != 0) {
        _Error(decoder, "CSC handler error\n");
    }
    while (EE_REGISTER(volatile int, 0x10002010) < 0) {
    }
    DisableDmac(3);
    RemoveDmacHandler(3, handlerId);
}
