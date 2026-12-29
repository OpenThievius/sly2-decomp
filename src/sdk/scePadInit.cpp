#include "types.h"
#include "sifremote.h"
extern "C" {
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
int scePadGetModVersion();
int func_00242E90(int arg);
int func_00236960(const char *format, ...);
extern int D_002C8308;
extern int g_paddata;
extern SifRpcClient g_clientdataPad[2];
int scePadInit(int arg) {
    D_002C8308 = 1;
    for (;;) {
        sceSifBindRpc(&g_clientdataPad[0], 0x80000100, 0);
        if (g_clientdataPad[0].field_0x24 != 0) {
            break;
        }
        for (int delay = 0x10000; delay != -1; delay--) {
        }
    }
    for (;;) {
        sceSifBindRpc(&g_clientdataPad[1], 0x80000101, 0);
        if (g_clientdataPad[1].field_0x24 != 0) {
            break;
        }
        for (int delay = 0x10000; delay != -1; delay--) {
        }
    }
    int version = scePadGetModVersion();
    int major = version >> 8;
    if (major != 4) {
        if (g_paddata != 0) {
            func_00236960("libpad: Module version mismatch ");
            func_00236960("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, major, version & 0xFF);
        }
        return 0;
    }
    return func_00242E90(arg);
}
}
