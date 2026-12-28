// SPDX-License-Identifier: GPL-3.0-or-later
#include "interrupts.h"
#include "mpeg.h"

#define IPU_CMD ((volatile u32 *)0x10002000)
#define IPU_CTRL ((volatile u32 *)0x10002010)
#define DMA3_CHCR ((volatile u32 *)0x1000B000)
#define DMA3_MADR ((volatile u32 *)0x1000B010)
#define DMA3_QWC ((volatile u32 *)0x1000B020)
#define DMA4_CHCR ((volatile u32 *)0x1000B400)
#define DMA4_MADR ((volatile u32 *)0x1000B410)
#define DMA4_QWC ((volatile u32 *)0x1000B420)
#define DMA_STAT ((volatile u32 *)0x1000E010)

struct DecoderMessage {
    int command;
    int field4[7];
};

struct TransferState {
    u32 quadwordCount;
    u32 address;
    int field8[2];
};

extern "C" {
int DispatchMpegCallback(MPEGHANDLE *handle, DecoderMessage *message); /* returns a status nobody here reads (src/sdk/DispatchMpegCallback.c) */
void FlushCache(int mode);
int AddDmacHandler_2(int channel, int (*handler)(int), int next, void *argument);
int HandleMpegDma4(int channel);
int func_00235248(int channel);
int DisableDmac(int channel);
void RemoveDmacHandler(int channel, int handlerId);
void ConvertColorInChunks(MPEGDEC *decoder, u32 outputAddress, int macroblockCount);
}

static inline void IssueCommand(MPEGDEC *decoder, u32 command)
{
    *IPU_CMD = command;
    decoder->commandState = command & 0xF0000000;
    u32 opcode = command & 0xF0000000;
    if (opcode == 0x20000000 || opcode == 0x30000000 || opcode == 0x40000000)
        decoder->commandPending = 0;
    else
        decoder->commandPending = 1;
}

static inline void DecodeSmall(MPEGDEC *decoder, u32 outputAddress, int macroblockCount)
{
    DecoderMessage message;
    int quadwordCount = macroblockCount << 6;
    while ((int)*IPU_CTRL < 0)
        ;
    int interruptsWereEnabled = DIntr();
    *DMA3_MADR = outputAddress & 0x0FFFFFFF;
    *DMA3_QWC = quadwordCount;
    *DMA3_CHCR = 0x100;
    if (interruptsWereEnabled != 0)
        EIntr();
    IssueCommand(decoder, macroblockCount | 0x70000000);
    message.command = 4;
    DispatchMpegCallback(decoder->handle, &message);
    while ((*DMA3_CHCR >> 8) & 1)
        ;
    while ((int)*IPU_CTRL < 0)
        ;
}

extern "C" void func_0024C670(MPEGDEC *decoder, MPEGPICTURE *picture)
{
    DecoderMessage message;
    TransferState transfer;
    int macroblockCount = picture->macroblockWidth * picture->macroblockHeight;
    message.command = 2;
    DispatchMpegCallback(decoder->handle, &message);
    if (*IPU_CTRL & 0x4000)
        *(u32 *)0x10002010 = 0x40000000;
    while ((int)*IPU_CTRL < 0)
        ;
    IssueCommand(decoder, 0);
    while ((int)*IPU_CTRL < 0)
        ;
    FlushCache(0);
    transfer.address = picture->address & 0x0FFFFFFF;
    transfer.quadwordCount = macroblockCount * 0x18;
    if (transfer.quadwordCount > 0xFFFF) {
        int handlerId = AddDmacHandler_2(4, HandleMpegDma4, 0, &transfer);
        *DMA_STAT = 0x10;
        func_00235248(4);
        int interruptsWereEnabled = DIntr();
        *DMA4_MADR = transfer.address;
        *DMA4_QWC = 0xFFFF;
        *DMA4_CHCR = 0x101;
        if (interruptsWereEnabled != 0)
            EIntr();
        transfer.address = (transfer.address + 0xFFFF0) & 0x0FFFFFFF;
        transfer.quadwordCount -= 0xFFFF;
        if (macroblockCount < 0x400)
            DecodeSmall(decoder, decoder->imageBuffer, macroblockCount);
        else
            ConvertColorInChunks(decoder, decoder->imageBuffer, macroblockCount);
        DisableDmac(4);
        RemoveDmacHandler(4, handlerId);
    } else {
        int interruptsWereEnabled = DIntr();
        *DMA4_MADR = picture->address & 0x0FFFFFFF;
        *DMA4_QWC = transfer.quadwordCount;
        *DMA4_CHCR = 0x101;
        if (interruptsWereEnabled != 0)
            EIntr();
        transfer.quadwordCount = 0;
        if (macroblockCount < 0x400)
            DecodeSmall(decoder, decoder->imageBuffer, macroblockCount);
        else
            ConvertColorInChunks(decoder, decoder->imageBuffer, macroblockCount);
    }
    message.command = 3;
    DispatchMpegCallback(decoder->handle, &message);
}
