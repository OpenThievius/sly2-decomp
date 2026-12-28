#include "types.h"
#include "sifremote.h"
extern "C" {
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
int scePadGetModVersion();
int func_00242E90(int arg);
int func_00236960(const char *format, ...);
extern int D_002C8308;
extern int D_002C830C;
extern SifRpcClient B_00450580[2];
int scePadInit(int arg) {
    D_002C8308 = 1;
    for (;;) {
        sceSifBindRpc(&B_00450580[0], 0x80000100, 0);
        if (B_00450580[0].field_0x24 != 0) {
            break;
        }
        for (int delay = 0x10000; delay != -1; delay--) {
        }
    }
    for (;;) {
        sceSifBindRpc(&B_00450580[1], 0x80000101, 0);
        if (B_00450580[1].field_0x24 != 0) {
            break;
        }
        for (int delay = 0x10000; delay != -1; delay--) {
        }
    }
    int version = scePadGetModVersion();
    int major = version >> 8;
    if (major != 4) {
        if (D_002C830C != 0) {
            func_00236960("libpad: Module version mismatch ");
            func_00236960("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, major, version & 0xFF);
        }
        return 0;
    }
    return func_00242E90(arg);
}
}
