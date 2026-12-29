/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
#include "sifremote.h"
#include "sdk_api.h"
extern "C" {
s32 func_00241F28(s32);
void sceSifInitRpc(s32 mode);
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
s32 sceSifCallRpc(SifRpcClient *client, s32 rpcNumber, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize,
                  void *endFunction, void *endArgument);
void func_00236960(const char *format, ...);
void func_0023B170(void *address, s32 size);
void ShutdownCd(void);
s32 SetCdPoweroffHandler(void);
extern s32 D_002C6750;
extern volatile s32 D_002C6760; // volatile-ok: libcdvd semaphore id, shared with the CD callback thread
extern volatile s32 g_fCdCallbackBlocked; // volatile-ok: busy flag that the interrupt handler HandleCdPoweroff reads
extern volatile s32 D_002C6768; // volatile-ok: libcdvd semaphore id, shared with the CD callback thread
extern volatile s32 g_idSemaCdScmd; // volatile-ok: libcdvd semaphore id, shared with the CD callback thread
extern s32 D_002C6778;
extern s32 D_002C677C;
extern s32 D_002C6784;
extern s32 D_002C6788;
extern s32 D_002C678C;
extern volatile s32 D_002C6790; // volatile-ok: bind state of a command client, written by every thread that sends it
extern s32 D_002C6794;
extern s32 D_002C6798;
extern s32 g_cCdInitBind;
extern s32 D_002C7940[4];
extern SifRpcClient g_clientdataCdInit;
extern s32 B_00450540;

/* what the CD service answers to the init command */
struct CdInitReply {
    s32 result;
    s32 cdvdfsvVersion; /* major version times 256 */
    s32 cdvdmanVersion;
    s32 debugMode; /* 0xFF: no version check, 0xFE: debug messages on */
};

s32 sceCdInit(s32 mode)
{
    CdInitReply *reply;
    s32 error;
    s32 result;
    s32 spinCount;
    s32 debugMode;
    s32 cdvdfsvVersion;
    s32 cdvdmanVersion;

    if (func_00241F28(1) != 0)
        return 0;
    sceSifInitRpc(0);
    g_fCdCallbackBlocked = 1;
    D_002C678C = -1;
    D_002C677C = -1;
    D_002C6794 = -1;
    D_002C6790 = -1;
    D_002C6798 = -1;
    D_002C6788 = -1;
    D_002C6778 = 0;
    g_cCdInitBind++;
    for (;;) {
        error = sceSifBindRpc(&g_clientdataCdInit, 0x80000592, 0);
        if (error < 0) {
            if (D_002C6750 > 0)
                func_00236960("Libcdvd bind err %d CD_Init %d\n", error, g_cCdInitBind);
            spinCount = 0x100000;
            while (spinCount--)
                ;
            continue;
        }
        if (g_clientdataCdInit.field_0x24 != 0) {
            D_002C6798 = 0;
            B_00450540 = mode;
            func_0023B170(&B_00450540, 4);
            reply = (CdInitReply *)D_002C7940;
            if (sceSifCallRpc(&g_clientdataCdInit, 0, 0, &B_00450540, 4, reply, sizeof(CdInitReply), 0, 0) < 0) {
                g_fCdCallbackBlocked = 0;
                return 0;
            }
            goto bound;
        }
        spinCount = 0x100000;
        while (spinCount--)
            ;
    }

bound:
    cdvdfsvVersion = *(s32 *)EE_UNCACHED(&reply->cdvdfsvVersion);
    cdvdmanVersion = *(s32 *)EE_UNCACHED(&reply->cdvdmanVersion);
    debugMode = *(s32 *)EE_UNCACHED(&reply->debugMode);
    result = 1;
    if (debugMode != 0xFF) {
        if (debugMode == 0xFE)
            D_002C6750 = 1;
        else if (cdvdfsvVersion / 256 < 2 || cdvdmanVersion / 256 < 2)
            result = 2;
    }
    g_fCdCallbackBlocked = 0;
    switch (mode) {
    case 5:
        if (D_002C6750 > 0)
            func_00236960("Libcdvd Exit\n");
        ShutdownCd();
        D_002C6768 = -1;
        g_idSemaCdScmd = -1;
        D_002C6760 = -1;
        D_002C6784 = 0;
        break;
    case 0:
    case 1:
    default:
        InitCdSemaphores();
        SetCdPoweroffHandler();
        D_002C6784 = 1;
        break;
    }
    return result;
}
}
