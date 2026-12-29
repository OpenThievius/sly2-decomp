/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sema.h"
#include "mcclient.h"
#include "sdk_api.h"
struct McReadCommand_450900 { int fd; int pad4; int pad8; int size; int pad10; int pad14; void *buffer; void *table; int pad20[4]; };
extern "C" {
int CreateSema(SEMAPARAM *);
int DeleteSema(int);
int SignalSema(int);
int WaitSema(int);
void func_00236960(const char *, ...);
void sceSifInitRpc(int);
int sceSifBindRpc(MCCLIENT *client, unsigned int rpcNumber, unsigned int mode);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT g_clientdataMc;
extern McReadCommand_450900 g_abMcRequest;
extern int g_abMcReply[];
extern int g_idSemaMc;
extern int g_idSemaMcCallback;
int sceMcInit(void) {
    SEMAPARAM param;
    int retries = 0;
    int delay;
    if (g_idSemaMc < 0) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = "sceMc_sema_regs";
        g_idSemaMc = CreateSema(&param);
        if (g_idSemaMc == -1) {
            return -0x65;
        }
        param.maxCount = 1;
        param.initCount = 0;
        param.option = "sceMc_sema_timer";
        g_idSemaMcCallback = CreateSema(&param);
        if (g_idSemaMcCallback == -1) {
            DeleteSema(g_idSemaMc);
            g_idSemaMc = -1;
            return -0x65;
        }
    }
    sceMcSync(0, 0, 0);
    WaitSema(g_idSemaMc);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&g_clientdataMc, 0x80000400, 0) < 0) {
            func_00236960("bind error libmc \n");
            for (;;) {
            }
        }
        if (g_clientdataMc.server != 0) {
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
    int result = sceSifCallRpc(&g_clientdataMc, 0xFE, 0, &g_abMcRequest, 0x30, g_abMcReply, 0xC, 0, 0);
    SignalSema(g_idSemaMc);
    if (result < 0) {
        g_clientdataMc.server = 0;
        return -0x5B;
    }
    if (g_abMcReply[1] < 0x20A) {
        func_00236960("libmc: too old release of mcserv.irx\n");
        g_clientdataMc.server = 0;
        return -0x78;
    }
    if (g_abMcReply[2] < 0x20E) {
        func_00236960("libmc: too old release of mcman.irx\n");
        g_clientdataMc.server = 0;
        return -0x79;
    }
    return g_abMcReply[0];
}
}
