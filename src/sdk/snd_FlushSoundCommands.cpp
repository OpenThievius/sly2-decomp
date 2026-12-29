// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sndcall.h"
#include "sdk_api.h"
int snd_GotReturns();
extern "C" {
extern char *g_pSndReturns;
extern int D_002C4654;
extern int D_002C4688;
extern int D_002C465C;
extern SndCallback g_pfnSndPendingCallback;
extern s64 g_idSndPendingCallback;
extern int g_abSndRpcReturn[];
extern int g_iSndBatch;
extern int *g_apSndCommandBuffer[];
extern SndCall *g_apSndCallTable[];
extern int *g_apSndReturnBuffer[];
extern unsigned int g_idSndBankLoad;
extern SndCall g_sndcallPending;
extern int D_002C4684;
extern int D_002C4658;
extern void (*D_002C4650)(int);

void FlushCache(int);
void snd_SendCurrentBatch__Fv(void);

int snd_FlushSoundCommands(void) {
    if (g_pSndReturns != 0) {
        if (snd_GotReturns() != 0) {
            if (D_002C465C != 0) {
                if (g_pfnSndPendingCallback != 0) {
                    g_pfnSndPendingCallback(g_abSndRpcReturn[1], g_idSndPendingCallback);
                }
                g_pfnSndPendingCallback = 0;
                D_002C465C = 0;
            } else {
                int slot = g_iSndBatch != 1;
                for (int index = 0; index < *g_apSndCommandBuffer[slot]; index++) {
                                        if (g_apSndCallTable[slot][index].function != 0) {
                        g_apSndCallTable[slot][index].function(g_apSndReturnBuffer[slot][index + 1], g_apSndCallTable[slot][index].argument);
                    }
                }
            }
        }
    }
    if (D_002C4688 != 0) {
        FlushCache(0);
        if (g_idSndBankLoad != 0xFFFFFFFF) {
            if (g_sndcallPending.function != 0) {
                void (*function)(int, s64) = g_sndcallPending.function;
                s64 argument = g_sndcallPending.argument;
                g_sndcallPending.function = 0;
                g_sndcallPending.argument = 0;
                function(g_idSndBankLoad, argument);
            }
            g_idSndBankLoad = 0;
            D_002C4688 = 0;
        }
    }
    if (g_pSndReturns == 0) {
        int *queue = g_apSndCommandBuffer[g_iSndBatch];
        if (*queue != 0 && D_002C4684 == 0) {
            snd_SendCurrentBatch__Fv();
        }
    }
    if (D_002C4654 != 0) {
        snd_StreamSafeCdSync(1);
        if (D_002C4658 != 0) {
            D_002C4654 = 0;
            void (*callback)(int) = D_002C4650;
            D_002C4658 = 0;
            if (callback != 0) {
                callback(1);
            }
        }
    }
    if (g_pSndReturns != 0 || D_002C4688 != 0) {
        return 1;
    }
    return 0;
}
}
