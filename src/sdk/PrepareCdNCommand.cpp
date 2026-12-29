#include "sdk_api.h"

extern "C" {
int sceSifBindRpc(int *client, unsigned int rpcNumber, unsigned int mode);
void sceSifInitRpc(int);
int PollSema(int);
void SignalSema(int);
int sceCdSync(int);
void func_00236960(const char *, ...);
extern int D_002C6750;
extern int g_cdNcmdCurrent;
extern volatile int D_002C6768; // volatile-ok: semaphore id shared with the CD library's other threads
extern int D_002C677C;
extern int g_clientdataCdNcmd[];

int PrepareCdNCommand(int command)
{
    int spinCount;
    InitCdSemaphores();
    if (D_002C6768 != PollSema(D_002C6768)) {
        if (D_002C6750 > 0) {
            func_00236960("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", command, g_cdNcmdCurrent);
        }
        return 0;
    }
    g_cdNcmdCurrent = command;
    if (sceCdSync(1) != 0) {
        SignalSema(D_002C6768);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_002C677C < 0) {
        for (;;) {
            if (sceSifBindRpc(g_clientdataCdNcmd, 0x80000595, 0) < 0) {
                if (D_002C6750 > 0) {
                    func_00236960("Libcdvd bind err N CMD\n");
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
            } else {
                if (g_clientdataCdNcmd[9] != 0) {
                    D_002C677C = 0;
                    break;
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
            }
        }
    }
    return 1;
}
}
