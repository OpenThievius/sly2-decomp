/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

/* A SIF command packet: a 16-byte header and up to 0x60 bytes of the sender's data. The IOP writes it through SIF DMA channel 5. */
typedef struct SifCommandPacket {
    volatile u8 size; // volatile-ok: the SIF DMA (channel 5) writes the packet; 0 means none has arrived
    u8 dataSize[3];
    void *destination;
    volatile s32 command; // volatile-ok: written by the SIF DMA (channel 5); the handler's index, bit 31 selects the system table
    u32 option;
    u128 data[6];
} SifCommandPacket;

typedef struct SifCommandHandler {
    void (*function)(SifCommandPacket *packet, void *argument);
    void *argument;
    u32 globalPointer;
} SifCommandHandler;

typedef struct SifCommandState {
    SifCommandPacket *receiveBuffer;
    void *sendBuffer;
    s32 registerValue;
    SifCommandHandler *systemHandlers;
    s32 systemHandlerCount;
    SifCommandHandler *userHandlers;
    s32 userHandlerCount;
    u32 *softwareRegisters;
} SifCommandState;

extern SifCommandState g_sifcmddata;
int func_00234E10(void);

/* The DMA channel 5 interrupt handler: copies the received packet, restarts the channel and calls the command's handler. `number` is
   the packet's size in bytes, then in quadwords, then the index of the handler. */
int HandleSifDmaInterrupt(int channel)
{
    SifCommandPacket packet;
    SifCommandState *state = &g_sifcmddata;
    SifCommandPacket *received = state->receiveBuffer;
    int number = received->size;
    int index;
    u128 *source;
    u128 *destination;

    if (number == 0)
        return 0;
    number = (number + 15) / 16;
    received->size = 0;
    source = (u128 *)received;
    destination = (u128 *)&packet;
    for (index = 0; index < number; index++)
        destination[index] = *source++;
    func_00234E10();
    if (packet.command < 0) {
        number = packet.command & 0x7FFFFFFF;
        if (number < state->systemHandlerCount) {
            void (*function)(SifCommandPacket *, void *) = state->systemHandlers[number].function;
            if (function != 0) {
                u32 savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(state->systemHandlers[number].globalPointer);
                function(&packet, state->systemHandlers[number].argument);
                SwapGlobalPointerFromRegisterClobber(savedGlobalPointer);
            }
        }
    } else {
        number = packet.command;
        if (number < state->userHandlerCount) {
            void (*function)(SifCommandPacket *, void *) = state->userHandlers[number].function;
            if (function != 0) {
                u32 savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(state->userHandlers[number].globalPointer);
                function(&packet, state->userHandlers[number].argument);
                SwapGlobalPointerFromRegisterClobber(savedGlobalPointer);
            }
        }
    }
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
