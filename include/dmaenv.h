/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DmaEnvironment, the SDK's DMA controller environment (sceDmaPutEnv writes it to the registers, sceDmaReset builds a cleared one on its
   stack): the stall source and drain channels, the release cycle and the memory drain mode, five halfword fields, a pointer (the ring
   buffer address) and a word. field0C is a pointer, so a host's is larger than retail's 0x14 bytes: declare a DmaEnvironment, never a
   buffer of its size. C++ only. */
#ifndef SLY2_DMAENV_H
#define SLY2_DMAENV_H

struct DmaEnvironment {
    unsigned char stallSource;
    unsigned char stallDrain;
    unsigned char releaseCycle;
    unsigned char memoryDrainMode;
    unsigned short field04;
    unsigned short field06;
    unsigned short field08;
    unsigned short field0A;
    void *field0C;
    unsigned int field10;
};

#if defined(__mips__)
typedef char check_DmaEnvironment_size[(sizeof(DmaEnvironment) == 0x14) ? 1 : -1];
#endif
#endif
