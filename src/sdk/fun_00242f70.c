/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "pad.h"
typedef struct SifDmaTransfer { void *source; void *destination; s32 size; s32 mode; } SifDmaTransfer;
s32 sceSifDmaStat(s32 id);
s32 sceSifSetDma(SifDmaTransfer *transfers, s32 count);
void func_00234F48(void *begin, void *end);
s32 func_00236960(const char *format, ...);
extern PADPORT B_004505D0[];
extern s32 D_002C830C;
s32 func_00242F70(s32 port, s32 slot)
{
    /* Sixteen records, one sent: retail has 0x100 bytes of locals with this one at the bottom (ruled 2026-12-25, as sly1-decomp
       does for the same routine of the pad library, source:sly1-decomp SendPadDma) */
    SifDmaTransfer transfers[16];
    PADACT *act = B_004505D0[port].slot[slot].act;
    char *destination;
    s32 id;
    if (B_004505D0[port].slot[slot].dmaId != 0 && sceSifDmaStat(B_004505D0[port].slot[slot].dmaId) >= 0) {
        if (D_002C830C != 0)
            func_00236960("libpad: sceSifSetDma faild\n");
        return 0;
    }
    act->counter++;
    destination = (char *)B_004505D0[port].slot[slot].dmaDestination + ((act->counter & 1) << 5);
    func_00234F48(act, (char *)act + 0x1F);
    transfers[0].destination = destination;
    transfers[0].source = act;
    transfers[0].size = 0x20;
    transfers[0].mode = 0;
    id = sceSifSetDma(transfers, 1);
    if (id == 0) {
        if (D_002C830C != 0)
            func_00236960("libpad: sceSifSetDma faild\n");
        return 0;
    }
    B_004505D0[port].slot[slot].dmaId = id;
    return 1;
}
