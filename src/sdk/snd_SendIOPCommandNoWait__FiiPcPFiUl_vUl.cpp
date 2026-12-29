// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "text_api.h"
typedef void (*SoundCallback)(int, u64);

struct SoundCallbackEntry {
    SoundCallback callback;
    int pad4;
    u64 value;
};

struct ExternalCommand {
    int field0;
    int field4;
    unsigned int length;
    char *data;
};

extern "C" {
void FlushCache(int);
void snd_InitCommandBuffer(void *, int);
void *memcpy(void *, const void *, unsigned int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
int sceSifCheckStatRpc(void *);
int snd_FlushSoundCommands(void);
extern char g_clientdataSnd[];
extern int g_abSndRpcReturn[];
extern char *g_pSndReturns;
extern int *g_apSndCommandBuffer[];
extern int g_acbSndCommandFree[];
extern SoundCallbackEntry *g_apSndCallTable[];
extern int g_iSndBatch;
extern int D_002C4684;
extern int D_002C46B8;
extern char RO_002AA1C8[];
extern char RO_002AA670[];
}

void snd_PostMessage(void);

void snd_SendIOPCommandNoWait(int command, int size, char *data, SoundCallback callback, u64 value)
{
    int paused = 0;

    if (D_002C4684 == 0 && g_pSndReturns == 0 && size == 0 && callback == 0) {
        snd_InitCommandBuffer(g_abSndRpcReturn, 1);
        while (sceSifCheckStatRpc(g_clientdataSnd) != 0) {
            if (D_002C46B8 == 0) {
                printf(RO_002AA1C8);
            }
            snd_FlushSoundCommands();
            FlushCache(0);
        }
        sceSifCallRpc(g_clientdataSnd, command, 1, 0, 0, g_abSndRpcReturn, 0xC, 0, 0);
        return;
    }
    int total = size + 4;
    int attempts = 0;
    if (total % 4 != 0) {
        total += 4 - total % 4;
    }
    if (total > 0x200) {
        printf("989snd ERROR: command too large!\n");
        for (;;) {
        }
    }
    while (*g_apSndCommandBuffer[g_iSndBatch] == 0x100 || g_acbSndCommandFree[g_iSndBatch] < total) {
        if (D_002C4684 != 0) {
            D_002C4684 = 0;
            paused = 1;
        }
        snd_FlushSoundCommands();
        if (attempts == 1 && D_002C46B8 == 0) {
            printf("snd_SendIOPCommandNoWait: BUFFER %d FULL(%d)! Sound stalled waiting for IOP comands to finish!\n", g_iSndBatch, *g_apSndCommandBuffer[g_iSndBatch]);
        }
        attempts++;
    }
    if (attempts != 0 && D_002C46B8 == 0) {
        printf(RO_002AA670, attempts);
    }
    if (paused) {
        D_002C4684 = 1;
    }
    char *destination = (char *)g_apSndCommandBuffer[g_iSndBatch] - (g_acbSndCommandFree[g_iSndBatch] - 0x1000);
    *(short *)destination = command;
    destination += 2;
    *(short *)destination = size;
    destination += 2;
    if (command != 0x68) {
        for (int index = 0; index < size; index++) {
            destination[index] = data[index];
        }
    } else {
        for (int index = 0; index < 0xC; index++) {
            destination[index] = data[index];
        }
        memcpy(destination + 0xC, ((ExternalCommand *)data)->data, ((ExternalCommand *)data)->length);
    }
    g_acbSndCommandFree[g_iSndBatch] -= total;
    g_apSndCallTable[g_iSndBatch][*g_apSndCommandBuffer[g_iSndBatch]].callback = callback;
    g_apSndCallTable[g_iSndBatch][*g_apSndCommandBuffer[g_iSndBatch]].value = value;
    snd_PostMessage();
}
