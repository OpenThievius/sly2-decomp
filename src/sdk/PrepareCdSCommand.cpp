#include "sdk_api.h"

extern "C" {
int sceSifBindRpc(int *client, unsigned int rpcNumber, unsigned int mode);
void sceSifInitRpc(int);
int PollSema(int);
void SignalSema(int);
int func_00241F28(int);
void func_00236960(const char *, ...);
extern int D_002C6750;
extern int g_cdScmdCurrent;
extern volatile int g_idSemaCdScmd; // volatile-ok: semaphore id shared with the CD library's other threads
extern int D_002C6794;
extern int g_clientdataCdScmd[];

int PrepareCdSCommand(int command)
{
    int spinCount;
    InitCdSemaphores();
    if (g_idSemaCdScmd != PollSema(g_idSemaCdScmd)) {
        if (D_002C6750 > 0) {
            func_00236960("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", command, g_cdScmdCurrent);
        }
        return 0;
    }
    g_cdScmdCurrent = command;
    if (func_00241F28(1) != 0) {
        SignalSema(g_idSemaCdScmd);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_002C6794 < 0) {
        for (;;) {
            if (sceSifBindRpc(g_clientdataCdScmd, 0x80000593, 0) < 0) {
                if (D_002C6750 > 0) {
                    func_00236960("Libcdvd bind err S cmd\n");
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
            } else {
                if (g_clientdataCdScmd[9] != 0) {
                    D_002C6794 = 0;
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
