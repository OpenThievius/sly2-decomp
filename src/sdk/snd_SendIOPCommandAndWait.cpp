// SPDX-License-Identifier: GPL-3.0-or-later
#include "text_api.h"
int snd_GotReturns();

extern "C" {
void FlushCache(int);
void snd_InitCommandBuffer(void *, int);
void *memcpy(void *, const void *, unsigned int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
int sceSifCheckStatRpc(void *);
int snd_FlushSoundCommands(void);

void snd_SendCurrentBatch__Fv(int);
extern char g_clientdataSnd[];
extern int g_abSndRpcReturn[];
extern char g_abSndRpcSend[];
extern char B_0044388C[];
extern char *g_pSndReturns;
extern int *g_apSndCommandBuffer[];
extern int g_iSndBatch;
extern int D_002C4684;
extern int D_002C46B8;
extern char RO_002AA1C8[];
struct ExternalCommand {
    int field0;
    int field4;
    unsigned int length;
    char *data;
};
int snd_SendIOPCommandAndWait(int command, int size, ExternalCommand *payload) {
    char *sourceBytes = (char *)payload;
    if (command != 0x68) {
        for (int index = 0; index < size; index++) {
            g_abSndRpcSend[index] = sourceBytes[index];
        }
    } else {
        if (payload->length + 0xC > 0x200) {
            printf("989snd ERROR: cannot send external command larger then 500 bytes!\n");
            for (;;) {
            }
        }
        for (int index = 0; index < 0xC; index++) {
            g_abSndRpcSend[index] = sourceBytes[index];
        }
        memcpy(B_0044388C, payload->data, payload->length);
    }
    while (g_pSndReturns != 0) {
        snd_FlushSoundCommands();
        FlushCache(0);
    }
    snd_InitCommandBuffer(g_abSndRpcReturn, 1);
    while (sceSifCheckStatRpc(g_clientdataSnd) != 0) {
        if (D_002C46B8 == 0) {
            printf(RO_002AA1C8);
        }
        snd_FlushSoundCommands();
        FlushCache(0);
    }
    if (size != 0) {
        sceSifCallRpc(g_clientdataSnd, command, 1, g_abSndRpcSend, size, g_abSndRpcReturn, 0xC, 0, 0);
    } else {
        sceSifCallRpc(g_clientdataSnd, command, 1, 0, 0, g_abSndRpcReturn, 0xC, 0, 0);
    }
    while (snd_GotReturns() == 0) {
    }
    int result = g_abSndRpcReturn[1];
    if (*g_apSndCommandBuffer[g_iSndBatch] != 0) {
        if (D_002C4684 == 0) {
            snd_SendCurrentBatch__Fv(*g_apSndCommandBuffer[g_iSndBatch]);
        }
    }
    return result;
}
}
