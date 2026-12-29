// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "text_api.h"
extern unsigned *g_pSndReturns;
extern int D_002C4644;
extern int D_002C46B8;
extern char g_clientdataSnd[];
extern "C" void FlushCache(int);
extern "C" int sceSifCheckStatRpc(char *);
int snd_GotReturns()
{
    FlushCache(0);
    if (g_pSndReturns == 0)
        return 1;
    if (sceSifCheckStatRpc(g_clientdataSnd) != 0)
        return 0;
    unsigned *returns = g_pSndReturns;
    unsigned first = returns[0];
    if (first == 0xFFFFFFFFu) {
        if (returns[D_002C4644 + 1] == first) {
            g_pSndReturns = 0;
            return 1;
        }
    }
    if (D_002C46B8 != 0)
        return 0;
    printf("989snd.c: Sif says RPC isn't busy, but we still don't have returns from the IOP!\n");
    return 0;
}
