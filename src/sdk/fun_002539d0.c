/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "interrupts.h"
#include "mpegcallback.h"

#define IPU_CMD ((volatile u32 *)0x10002000)
#define DMA4_CHCR ((volatile u32 *)0x1000B400)
#define DMA4_MADR ((volatile u32 *)0x1000B410)
#define DMA4_QWC ((volatile u32 *)0x1000B420)

extern int func_0024B670(MPEGHANDLE *handle, sceMpegCbData *message);
extern void func_0024FA38(MPEGDEC *decoder, const char *message);
extern u32 func_00252148(MPEGDEC *decoder, int bitCount);
extern void func_002536B8(MPEGHANDLE *handle);
extern void func_002542B8(MPEGDEC *decoder);
extern void func_00254488(MPEGDEC *decoder);
extern char D_002C84C0[];
extern char D_002C8500[];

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
    func_0024B670(decoder->handle, &message);
    func_00254488(decoder);
    *IPU_CMD = 0;
    func_00254488(decoder);
    interruptsWereEnabled = func_00239450();
    *DMA4_MADR = (u32)matrix & 0x0FFFFFFF;
    *DMA4_QWC = 4;
    *DMA4_CHCR = 0x101;
    if (interruptsWereEnabled != 0)
        func_002394A0();
    IssueCommand(decoder, command);
    func_00254488(decoder);
    message.type = 3;
    func_0024B670(decoder->handle, &message);
}

void func_002539D0(MPEGDEC *decoder)
{
    u32 header;

    decoder->targetE8 = 0;
    header = func_00252148(decoder, 0x20);
    decoder->field_0x138 = (header >> 8) & 0xFFF;
    decoder->field_0x134 = header >> 20;
    if (decoder->field_0x138 > 2800)
        func_0024FA38(decoder, "vertical size > 2800");
    header = func_00252148(decoder, 0x1E);
    decoder->field_0x144 = header >> 12;
    decoder->field_0x148 = (header >> 1) & 0x3FF;
    decoder->loadIntraQuantizerMatrix = func_00252148(decoder, 1);
    if (decoder->loadIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x50000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, D_002C84C0, 0x50000000);
    }
    decoder->loadNonIntraQuantizerMatrix = func_00252148(decoder, 1);
    if (decoder->loadNonIntraQuantizerMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x58000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, D_002C8500, 0x58000000);
    }
    func_002542B8(decoder);
    func_002536B8(decoder->handle);
}
