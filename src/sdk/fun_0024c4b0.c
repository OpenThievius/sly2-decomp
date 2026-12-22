// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
#include "ee.h"

typedef struct DecoderMessage {
    int command;
    int field4[7];
} DecoderMessage;

/* what the channel 3 interrupt handler func_0024CB48 works from: it restarts the IPU colour conversion for the next macroblocks */
typedef struct ColorConversion {
    volatile int passesDone; // volatile-ok: the DMA interrupt handler func_0024CB48 (0x24CB48) advances it
    int error;
    int macroblocksLeft;
    u32 address;
    int passCount;
} ColorConversion;

int func_0024B670(MPEGHANDLE *handle, DecoderMessage *message);
int AddDmacHandler_2(int channel, int (*handler)(int, void *), int next, void *argument);
int func_0024CB48(int channel, void *argument);
int func_00235248(int channel);
int func_002351E0(int channel);
int func_00239450(void);
void func_002394A0(void);
int RemoveDmacHandler(int channel, int handlerId);
void func_0024FA38(MPEGDEC *decoder, const char *message);

/* starts DMA channel 3 (from the IPU) with interrupts off, and turns them back on only if they were on */
#define START_DMA_FROM_IPU(address, quadwordCount)                         \
    do {                                                                   \
        int interruptsWereEnabled = func_00239450();                       \
        EE_REGISTER(volatile u32, 0x1000B010) = EE_PHYSICAL(address);      \
        EE_REGISTER(volatile u32, 0x1000B020) = (quadwordCount);           \
        EE_REGISTER(volatile u32, 0x1000B000) = 0x100;                     \
        if (interruptsWereEnabled != 0)                                    \
            func_002394A0();                                               \
    } while (0)

void func_0024C4B0(MPEGDEC *decoder, u32 outputAddress, int macroblockCount)
{
    DecoderMessage message;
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
    message.command = 4;
    func_0024B670(decoder->handle, &message);
    while (conversion.passesDone < conversion.passCount) {
    }
    if (conversion.error != 0) {
        func_0024FA38(decoder, "CSC handler error\n");
    }
    while (EE_REGISTER(volatile int, 0x10002010) < 0) {
    }
    func_002351E0(3);
    RemoveDmacHandler(3, handlerId);
}
