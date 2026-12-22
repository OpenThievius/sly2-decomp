/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

#define IPU_CMD ((volatile u32 *)0x10002000)
#define DMA4_CHCR ((volatile u32 *)0x1000B400)
#define DMA4_MADR ((volatile u32 *)0x1000B410)
#define DMA4_QWC ((volatile u32 *)0x1000B420)

typedef struct DecoderMessage {
    int command;
    int field4[7];
} DecoderMessage;

typedef struct Decoder {
    char field0[0xE8];
    int fieldE8;
    char fieldEC[0x134 - 0xEC];
    u32 horizontalSize;
    int verticalSize;
    char field13C[0x144 - 0x13C];
    u32 bitRate;
    u32 bufferSize;
    char field14C[0x828 - 0x14C];
    int busy;
    u32 lastCommand;
    char field830[0x850 - 0x830];
    u32 loadsIntraMatrix;
    u32 loadsNonIntraMatrix;
    char field858[0x868 - 0x858];
    int semaphore;
} Decoder;

extern int func_00239450(void);
extern void func_002394A0(void);
extern int func_0024B670(int semaphore, DecoderMessage *message);
extern void func_0024FA38(Decoder *decoder, const char *message);
extern u32 func_00252148(Decoder *decoder, int bitCount);
extern void func_002536B8(int semaphore);
extern void func_002542B8(Decoder *decoder);
extern void func_00254488(Decoder *decoder);
extern char D_002C84C0[];
extern char D_002C8500[];

static inline void IssueCommand(Decoder *decoder, u32 command)
{
    u32 opcode;

    *IPU_CMD = command;
    decoder->lastCommand = command & 0xF0000000;
    opcode = command & 0xF0000000;
    if (opcode == 0x20000000 || opcode == 0x30000000 || opcode == 0x40000000)
        decoder->busy = 0;
    else
        decoder->busy = 1;
}

/* Feed a default quantizer matrix to the IPU through DMA channel 4. */
static inline void LoadDefaultMatrix(Decoder *decoder, const char *matrix, u32 command)
{
    DecoderMessage message;
    int interruptsWereEnabled;

    message.command = 2;
    func_0024B670(decoder->semaphore, &message);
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
    message.command = 3;
    func_0024B670(decoder->semaphore, &message);
}

void func_002539D0(Decoder *decoder)
{
    u32 header;

    decoder->fieldE8 = 0;
    header = func_00252148(decoder, 0x20);
    decoder->verticalSize = (header >> 8) & 0xFFF;
    decoder->horizontalSize = header >> 20;
    if (decoder->verticalSize > 2800)
        func_0024FA38(decoder, "vertical size > 2800");
    header = func_00252148(decoder, 0x1E);
    decoder->bitRate = header >> 12;
    decoder->bufferSize = (header >> 1) & 0x3FF;
    decoder->loadsIntraMatrix = func_00252148(decoder, 1);
    if (decoder->loadsIntraMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x50000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, D_002C84C0, 0x50000000);
    }
    decoder->loadsNonIntraMatrix = func_00252148(decoder, 1);
    if (decoder->loadsNonIntraMatrix != 0) {
        func_00254488(decoder);
        IssueCommand(decoder, 0x58000000);
        func_00254488(decoder);
    } else {
        LoadDefaultMatrix(decoder, D_002C8500, 0x58000000);
    }
    func_002542B8(decoder);
    func_002536B8(decoder->semaphore);
}
