#include "types.h"
#include "ee.h"
extern "C" {
int PrepareCdNCommand(int);
int sceSifCallRpc(int *, int, int, void *, int, int *, int, int, int);
int SignalSema(int);
extern int D_002C67C0;
extern int g_clientdataCdNcmd;
extern int D_002C6768;
int sceCdNcmdDiskReady(void) {
    if (!PrepareCdNCommand(2)) {
        return 0;
    }
    int *buffer = &D_002C67C0;
    int result = sceSifCallRpc(&g_clientdataCdNcmd, 0xE, 0, 0, 0, buffer, 4, 0, 0);
    if (result < 0) {
        SignalSema(D_002C6768);
        return 0;
    }
    int value = *(int *)EE_UNCACHED(buffer);
    SignalSema(D_002C6768);
    return value;
}
}
