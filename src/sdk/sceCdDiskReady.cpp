// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
extern "C" {
struct SifClient_2423D8 {
    char field_0x0[0x24];
    int field_0x24;
};
extern SifClient_2423D8 B_00450510;
extern int B_00450550;
extern char D_002C7940[];
extern int D_002C6750;
extern volatile int D_002C676C; // volatile-ok: semaphore id shared with the CD library's other threads
extern int D_002C6780;
extern int D_002C6790;
int sceSifBindRpc(SifClient_2423D8 *client, unsigned int rpcNumber, unsigned int mode);
int sceSifCallRpc(SifClient_2423D8 *client, int rpcNumber, int mode, void *sendBuffer, int sendSize,
                  void *receiveBuffer, int receiveSize, void *endFunction, void *endParameter);
void sceSifInitRpc(int);
int PollSema(int);
void SignalSema(int);
void func_00236960(const char *, ...);
void func_00241A30(void);
int func_00241F28(int);
int func_00239450(void);
void func_002394A0(void);
void func_0023B170(void *, int);

int sceCdDiskReady(int mode)
{
    int spinCount;
    int interruptsWereEnabled;
    int result;

    if (D_002C6750 > 0) {
        func_00236960("OLD DiskReady Call\n");
    }
    interruptsWereEnabled = func_00239450();
    D_002C6780 = 1;
    if (interruptsWereEnabled != 0) {
        func_002394A0();
    }
    func_00241A30();
    if (D_002C676C != PollSema(D_002C676C)) {
        return 6;
    }
    if (func_00241F28(1) != 0) {
        SignalSema(D_002C676C);
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (D_002C6790 < 0) {
        for (;;) {
            if (sceSifBindRpc(&B_00450510, 0x8000059A, 0) < 0) {
                if (D_002C6750 > 0) {
                    func_00236960("Libcdvd bind err CdDiskReady\n");
                }
                spinCount = 0x100000;
                do {
                    spinCount--;
                } while (spinCount != -1);
                continue;
            }
            if (B_00450510.field_0x24 != 0) {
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
    if (sceSifCallRpc(&B_00450510, 0, 0, &B_00450550, 4, D_002C7940, 4, 0, 0) < 0) {
        SignalSema(D_002C676C);
        return (mode != 8) ? 6 : -1;
    }
    if (D_002C6750 > 0) {
        func_00236960("DiskReady ended\n");
    }
    result = *(int *)EE_UNCACHED(D_002C7940);
    SignalSema(D_002C676C);
    return result;
}
}
