#include "types.h"

extern "C" {
s32 sceSifCheckStatRpc(void *);
void FlushCache(s32);
void snd_InitCommandBuffer(s32, s32, s32 *);
int printf(const char *format, ...);
s32 sceSifCallRpc(void *, s32, s32, s32 *, s32, s32, s32, s32, s32);
extern char g_clientdataSnd[];
extern s32 *g_apSndCommandBuffer[];
extern s32 g_acbSndCommandFree[];
extern s32 g_apSndReturnBuffer[];
extern s32 g_iSndBatch;
extern s32 D_002C46B8;
extern char RO_002AA1C8[];

void snd_SendCurrentBatch__Fv(void) {
    s32 first = g_apSndReturnBuffer[g_iSndBatch];
    s32 index = g_iSndBatch;
    snd_InitCommandBuffer(first, *g_apSndCommandBuffer[index], g_apSndCommandBuffer[index]);
    while (sceSifCheckStatRpc(g_clientdataSnd) != 0) {
        if (D_002C46B8 == 0) {
            printf(RO_002AA1C8);
        }
        FlushCache(0);
    }
    index = g_iSndBatch;
    sceSifCallRpc(g_clientdataSnd, 0x4D, 1, g_apSndCommandBuffer[index], 0x1000 - g_acbSndCommandFree[index], g_apSndReturnBuffer[index], (*g_apSndCommandBuffer[index] * 4) + 8, 0, 0);
    s32 value = g_iSndBatch != 1;
    g_iSndBatch = value;
    *g_apSndCommandBuffer[value] = 0;
    g_acbSndCommandFree[value] = 0xFFC;
}
}
