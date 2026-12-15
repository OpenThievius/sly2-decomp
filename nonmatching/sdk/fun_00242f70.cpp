// SPDX-License-Identifier: GPL-3.0-or-later
#include "pad.h"
extern "C" {
struct SifDmaEntry { void *source; void *destination; int size; int mode; };
extern PADPORT B_004505D0[];
extern int D_002C830C;
extern const char D_002AB6D0[];
int sceSifDmaStat(unsigned int);
unsigned int sceSifSetDma(SifDmaEntry *, int);
void func_00234F48(char *, char *);
int func_00236960(const char *, ...);

int func_00242F70(int port, int slot)
{
    PADSLOT *entry = &B_004505D0[port].slot[slot];
    if (entry->dmaId == 0 || sceSifDmaStat(entry->dmaId) < 0) {
        PADACT *request = entry->act;
        int counter = ++request->counter;
        char *destination = (char *)entry->dmaDestination + ((counter & 1) << 5);
        func_00234F48((char *)request, (char *)request + 0x1F);
        SifDmaEntry dma;
        dma.source = request;
        dma.destination = destination;
        dma.size = 0x20;
        dma.mode = 0;
        unsigned int id = sceSifSetDma(&dma, 1);
        if (id != 0) {
            entry->dmaId = id;
            return 1;
        }
    }
    if (D_002C830C)
        func_00236960(D_002AB6D0);
    return 0;
}
}
