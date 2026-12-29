/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "pad.h"
#include "sifdmatransfer.h"
s32 sceSifDmaStat(s32 id);
s32 sceSifSetDma(SIFDMATRANSFER *transfers, s32 count);
void func_00234F48(void *begin, void *end);
s32 func_00236960(const char *format, ...);
extern PADPORT g_apadport[];
extern s32 g_paddata;
s32 func_00242F70(s32 port, s32 slot)
{
    /* Sixteen records, one sent: 0x100 bytes of locals with this one at the bottom (ruled 2026-12-25, as sly1-decomp
       does for the same routine of the pad library, source:sly1-decomp SendPadDma) */
    SIFDMATRANSFER transfers[16];
    PADACT *act = g_apadport[port].slot[slot].act;
    char *destination;
    s32 id;
    if (g_apadport[port].slot[slot].dmaId != 0 && sceSifDmaStat(g_apadport[port].slot[slot].dmaId) >= 0) {
        if (g_paddata != 0)
            func_00236960("libpad: sceSifSetDma faild\n");
        return 0;
    }
    act->counter++;
    destination = (char *)g_apadport[port].slot[slot].dmaDestination + ((act->counter & 1) << 5);
    func_00234F48(act, (char *)act + 0x1F);
    transfers[0].destination = destination;
    transfers[0].source = act;
    transfers[0].size = 0x20;
    transfers[0].attributes = 0;
    id = sceSifSetDma(transfers, 1);
    if (id == 0) {
        if (g_paddata != 0)
            func_00236960("libpad: sceSifSetDma faild\n");
        return 0;
    }
    g_apadport[port].slot[slot].dmaId = id;
    return 1;
}
