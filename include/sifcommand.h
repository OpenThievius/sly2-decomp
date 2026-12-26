/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK's SIF commands: the state at 0x44EDD8 with its two tables of command handlers. func_0023AAF0 sets it up, func_0023ADA8 adds a
   handler, func_0023AE20 removes one and func_0023B028 (the interrupt handler of DMA channel 5) calls the one a packet names; the names
   are from there. C and C++. */
#ifndef SLY2_SIFCOMMAND_H
#define SLY2_SIFCOMMAND_H
#include "types.h"

typedef struct SifCommandHandler {
    /* 0x0 */ void (*function)();
    /* 0x4 */ void *argument;
    /* 0x8 */ u32 globalPointer; /* the $gp of the code that registered it */
} SifCommandHandler;

typedef struct SifCommandState {
    /* 0x00 */ void *receiveBuffer;  /* uncached alias of the buffer the IOP writes packets to */
    /* 0x04 */ void *sendBuffer;     /* the same for the packets sent */
    /* 0x08 */ s32 registerValue;
    /* 0x0C */ SifCommandHandler *systemHandlers; /* the commands with bit 31 set */
    /* 0x10 */ s32 systemHandlerCount;
    /* 0x14 */ void *userHandlers;   /* SifCommandHandler entries; func_0023AAF0 only matches with an untyped pointer here */
    /* 0x18 */ s32 userHandlerCount;
    /* 0x1C */ u32 *softwareRegisters;
} SifCommandState;
#endif
