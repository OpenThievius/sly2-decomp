/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "interrupts.h"
#include "mpegcallback.h"

#define IPU_CMD ((volatile u32 *)0x10002000)
#define DMA4_CHCR ((volatile u32 *)0x1000B400)
#define DMA4_MADR ((volatile u32 *)0x1000B410)
#define DMA4_QWC ((volatile u32 *)0x1000B420)

extern int DispatchMpegCallback(MPEGHANDLE *handle, sceMpegCbData *message);
extern void _Error(MPEGDEC *decoder, const char *message);
extern u32 GetIpuBits(MPEGDEC *decoder, int bitCount);
extern void InitMpegFrameBuffers(MPEGHANDLE *handle);
extern void _extensionAndUserData(MPEGDEC *decoder);
extern void func_00254488(MPEGDEC *decoder);
extern char g_abQuantIntraDefault[];
extern char g_abQuantNonIntraDefault[];

static inline void IssueCommand(MPEGDEC *decoder, u32 command)
{
    u32 opcode;

    *IPU_CMD = command;
    decoder->commandState = command & 0xF0000000;
    opcode = command & 0xF0000000;
    if (opcode == 0x20000000 || opcode == 0x30000000 || opcode == 0x40000000)
        decoder->commandPending = 0;
    else
        decoder->commandPending = 1;
}

/* Feed a default quantizer matrix to the IPU through DMA channel 4. */
static inline void LoadDefaultMatrix(MPEGDEC *decoder, const char *matrix, u32 command)
{
    sceMpegCbData message;
    int interruptsWereEnabled;

    message.type = 2;
    DispatchMpegCallback(decoder->handle, &message);
    func_00254488(decoder);
    *IPU_CMD = 0;
    func_00254488(decoder);
    interruptsWereEnabled = DIntr();
    *DMA4_MADR = (u32)matrix & 0x0FFFFFFF;
    *DMA4_QWC = 4;
    *DMA4_CHCR = 0x101;
    if (interruptsWereEnabled != 0)
        EIntr();
    IssueCommand(decoder, command);
    func_00254488(decoder);
    message.type = 3;
    DispatchMpegCallback(decoder->handle, &message);
}

void _sequenceHeader(MPEGDEC *decoder)
{
    u32 header;

    decoder->targetE8 = 0;
    header = GetIpuBits(decoder, 0x20);
    decoder->field_0x138 = (header >> 8) & 0xFFF;
    decoder->field_0x134 = header >> 20;
    if (decoder->field_0x138 > 2800)
        _Error(decoder, "vertical size > 2800");
    header = GetIpuBits(decoder, 0x1E);
    decoder->field_0x144 = header >> 12;
    decoder->field_0x148 = (header >> 1) & 0x3FF;
    decoder->loadIntraQuantizerMatrix = GetIpuBits(decoder, 1);
    if (decoder->loadIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x50000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, g_abQuantIntraDefault, 0x50000000);
    }
    decoder->loadNonIntraQuantizerMatrix = GetIpuBits(decoder, 1);
    if (decoder->loadNonIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x58000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, g_abQuantNonIntraDefault, 0x58000000);
    }
    _extensionAndUserData(decoder);
    InitMpegFrameBuffers(decoder->handle);
}
