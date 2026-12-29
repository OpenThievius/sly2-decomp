#include "sifremote.h"

extern struct SifRpcClient g_clientdataIopHeap;
extern int D_002C4A94;
extern int sceSifBindRpc(struct SifRpcClient *client, int serverId, int mode);

int func_00238BD0(void)
{
    int count;
    while (1) {
        if (sceSifBindRpc(&g_clientdataIopHeap, 0x80000003, 0) < 0) {
            return -1;
        }
        if (g_clientdataIopHeap.field_0x24 != 0) {
            D_002C4A94 = 0;
            break;
        }
        count = 0x100000;
        while (count-- != 0) {
        }
    }
    return 0;
}
