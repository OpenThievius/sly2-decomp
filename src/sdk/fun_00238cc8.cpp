#include "types.h"
#include "sifremote.h"
extern "C" {
extern SifRpcClient g_clientdataIopHeap;
extern s32 g_abIopHeapReply;
extern s32 g_abIopHeapRequest;
extern s32 D_002C4A94;
s32 sceSifCallRpc(SifRpcClient *, u32, u32, void *, u32, void *, u32, void *, void *);
s32 func_00238CC8(s32 arg0) {
    if (D_002C4A94 < 0) return 0;
    g_abIopHeapRequest = arg0;
    s32 r = sceSifCallRpc(&g_clientdataIopHeap, 2, 0, &g_abIopHeapRequest, 4, &g_abIopHeapReply, 4, 0, 0);
    if (r < 0) return -1;
    return g_abIopHeapReply;
}
}
