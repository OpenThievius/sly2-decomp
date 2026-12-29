#include "types.h"
#include "ee.h"

extern s32 g_idSemaCdScmd;
extern s32 D_002C7940;
extern s32 g_clientdataCdScmd;

s32 PrepareCdSCommand(s32);
void SignalSema(s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceCdGetError(void) {
    s32 result;
    s32 value;

    if (PrepareCdSCommand(3) == 0) {
        return -1;
    }
    result = sceSifCallRpc(&g_clientdataCdScmd, 4, 0, 0, 0, &D_002C7940, 4, 0, 0);
    if (result < 0) {
        SignalSema(g_idSemaCdScmd);
        return -1;
    }
    value = *(s32 *)EE_UNCACHED(&D_002C7940);
    SignalSema(g_idSemaCdScmd);
    return value;
}
