/* SPDX-License-Identifier: GPL-3.0-or-later */
struct SemaParam_243CB0 { int attr; int maxCount; int initCount; int field0C; int field10; const char *name; };
struct McClient_450880 { int pad0[9]; int server; int pad28[7]; };
struct McReadCommand_450900 { int fd; int pad4; int pad8; int size; int pad10; int pad14; void *buffer; void *table; int pad20[4]; };
extern "C" {
int CreateSema(SemaParam_243CB0 *);
int DeleteSema(int);
int SignalSema(int);
int WaitSema(int);
void func_00236960(const char *, ...);
int sceMcSync(int mode, int *command, int *result);
void sceSifInitRpc(int);
int sceSifBindRpc(McClient_450880 *client, unsigned int rpcNumber, unsigned int mode);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern McClient_450880 B_00450880;
extern McReadCommand_450900 B_00450900;
extern int B_00451E40[];
extern int D_002C8354;
extern int D_002C8358;
int sceMcInit(void) {
    SemaParam_243CB0 param;
    int retries = 0;
    int delay;
    int result;
    if (D_002C8354 < 0) {
        param.initCount = 1;
        param.maxCount = 1;
        param.name = "sceMc_sema_regs";
        D_002C8354 = CreateSema(&param);
        if (D_002C8354 == -1) {
            return -0x65;
        }
        param.maxCount = 1;
        param.initCount = 0;
        param.name = "sceMc_sema_timer";
        D_002C8358 = CreateSema(&param);
        if (D_002C8358 == -1) {
            DeleteSema(D_002C8354);
            D_002C8354 = -1;
            return -0x65;
        }
    }
    sceMcSync(0, 0, 0);
    WaitSema(D_002C8354);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&B_00450880, 0x80000400, 0) < 0) {
            func_00236960("bind error libmc \n");
            for (;;) {
            }
        }
        if (B_00450880.server != 0) {
            break;
        }
        delay = 0x100000;
        while (--delay != 0) {
        }
        retries++;
        if (retries >= 0x200) {
            func_00236960("bind error libmc \n");
            return -0x5B;
        }
    }
    result = sceSifCallRpc(&B_00450880, 0xFE, 0, &B_00450900, 0x30, B_00451E40, 0xC, 0, 0);
    SignalSema(D_002C8354);
    if (result < 0) {
        B_00450880.server = 0;
        return -0x5B;
    }
    if (B_00451E40[1] < 0x20A) {
        func_00236960("libmc: too old release of mcserv.irx\n");
        B_00450880.server = 0;
        return -0x78;
    }
    if (B_00451E40[2] < 0x20E) {
        func_00236960("libmc: too old release of mcman.irx\n");
        B_00450880.server = 0;
        return -0x79;
    }
    return B_00451E40[0];
}
}
