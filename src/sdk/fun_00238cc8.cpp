#include "types.h"
#include "sifremote.h"
extern "C" {
extern SifRpcClient B_0044BE80;
extern s32 B_0044BEC0;
extern s32 B_0044BF00;
extern s32 D_002C4A94;
s32 sceSifCallRpc(SifRpcClient *, u32, u32, void *, u32, void *, u32, void *, void *);
s32 func_00238CC8(s32 arg0) {
    s32 r;
    if (D_002C4A94 < 0) return 0;
    B_0044BF00 = arg0;
    r = sceSifCallRpc(&B_0044BE80, 2, 0, &B_0044BF00, 4, &B_0044BEC0, 4, 0, 0);
    if (r < 0) return -1;
    return B_0044BEC0;
}
}
