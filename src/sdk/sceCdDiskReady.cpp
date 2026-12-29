// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "interrupts.h"
#include "sdk_api.h"
extern "C" {
struct SifClient_2423D8 {
    char field_0x0[0x24];
    int field_0x24;
};
extern SifClient_2423D8 g_clientdataCdDiskReady;
extern int B_00450550;
extern char D_002C7940[];
extern int D_002C6750;
extern volatile int g_idSemaCdScmd; // volatile-ok: semaphore id shared with the CD library's other threads
extern int D_002C6780;
extern int D_002C6790;
int sceSifBindRpc(SifClient_2423D8 *client, unsigned int rpcNumber, unsigned int mode);
int sceSifCallRpc(SifClient_2423D8 *client, int rpcNumber, int mode, void *sendBuffer, int sendSize,
                  void *receiveBuffer, int receiveSize, void *endFunction, void *endParameter);
void sceSifInitRpc(int);
int PollSema(int);
void SignalSema(int);
void func_00236960(const char *, ...);
int func_00241F28(int);
void func_0023B170(void *, int);

int sceCdDiskReady(int mode)
{
    int spinCount;

    if (D_002C6750 > 0) {
        func_00236960("OLD DiskReady Call\n");
    }
    int interruptsWereEnabled = DIntr();
    D_002C6780 = 1;
    if (interruptsWereEnabled != 0) {
        EIntr();
    }
    InitCdSemaphores();
    if (g_idSemaCdScmd != PollSema(g_idSemaCdScmd)) {
        return 6;
    }
    if (func_00241F28(1) != 0) {
        SignalSema(g_idSemaCdScmd);
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (D_002C6790 < 0) {
        for (;;) {
            if (sceSifBindRpc(&g_clientdataCdDiskReady, 0x8000059A, 0) < 0) {
                if (D_002C6750 > 0) {
                    func_00236960("Libcdvd bind err CdDiskReady\n");
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
                continue;
            }
            if (g_clientdataCdDiskReady.field_0x24 != 0) {
                D_002C6790 = 0;
                break;
            }
            spinCount = 0x100000;
            do {
                spinCount--;
            } while (spinCount != -1);
        }
    }
    B_00450550 = mode;
    func_0023B170(&B_00450550, 4);
    if (sceSifCallRpc(&g_clientdataCdDiskReady, 0, 0, &B_00450550, 4, D_002C7940, 4, 0, 0) < 0) {
        SignalSema(g_idSemaCdScmd);
        return (mode != 8) ? 6 : -1;
    }
    if (D_002C6750 > 0) {
        func_00236960("DiskReady ended\n");
    }
    int result = *(int *)EE_UNCACHED(D_002C7940);
    SignalSema(g_idSemaCdScmd);
    return result;
}
}
