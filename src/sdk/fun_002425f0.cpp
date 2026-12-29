// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "sifremote.h"
#include "interrupts.h"
#include "sdk_api.h"
extern "C" {
extern SifRpcClient g_clientdataCdDiskReady;
extern int B_00450550;
extern char D_002C81C0[];
extern int D_002C6750;
extern volatile int D_002C6770; // volatile-ok: semaphore id shared with the CD library's other threads
extern int D_002C6780;
extern int D_002C6790;
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
int sceSifCallRpc(SifRpcClient *client, int rpcNumber, int mode, void *sendBuffer, int sendSize,
                  void *receiveBuffer, int receiveSize, void *endFunction, void *endParameter);
void sceSifInitRpc(int);
int PollSema(int);
void SignalSema(int);
void func_00236960(const char *, ...);
void func_0023B170(void *, int);
int sceCdDiskReady(int);

int func_002425F0(int mode)
{
    int spinCount;

    if (D_002C6750 > 0) {
        func_00236960("NEW DiskReady Call\n");
    }
    InitCdSemaphores();
    if (D_002C6770 != PollSema(D_002C6770)) {
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    int retries = 0;
    if (D_002C6790 < 0) {
        for (;;) {
            if (sceSifBindRpc(&g_clientdataCdDiskReady, 0x8000059C, 0) < 0) {
                if (D_002C6750 > 0) {
                    func_00236960("Libcdvd bind err CdDiskReady\n");
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
            } else {
                if (g_clientdataCdDiskReady.field_0x24 != 0) {
                    D_002C6790 = 0;
                    break;
                }
                if (retries >= 0x11) {
                    SignalSema(D_002C6770);
                    return sceCdDiskReady(mode);
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
                retries++;
            }
        }
    }
    int interruptsWereEnabled = DIntr();
    D_002C6780 = 0;
    if (interruptsWereEnabled != 0) {
        EIntr();
    }
    B_00450550 = mode;
    func_0023B170(&B_00450550, 4);
    if (sceSifCallRpc(&g_clientdataCdDiskReady, 0, 0, &B_00450550, 4, D_002C81C0, 4, 0, 0) < 0) {
        SignalSema(D_002C6770);
        return (mode != 8) ? 6 : -1;
    }
    if (D_002C6750 > 0) {
        func_00236960("DiskReady ended\n");
    }
    int result = *(int *)EE_UNCACHED(D_002C81C0);
    SignalSema(D_002C6770);
    return result;
}
}
