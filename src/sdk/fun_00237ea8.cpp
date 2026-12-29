// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sema.h"
#include "fileslot.h"
#include "sdk_api.h"
extern "C" {
struct OpenRequest {
    int semaphore;
    int *result;
    int resultSize;
    int flags;
    int mode;
    char path[0x400];
    int slotIndex;
};
int CreateSema(SEMAPARAM *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
struct FILESLOT *new_iob(void);
int func_00237DE0(void);
extern OpenRequest g_abFsRequest;
extern FILESLOT g_afileslot[32];
extern int g_abFsReply[];
extern u8 g_clientdataFs[];
extern int g_fSceFsInitialized;
extern int D_002C4A88;

int func_00237EA8(const char *path, int flags, ...) {
    OpenRequest *request = &g_abFsRequest;
    SEMAPARAM param;
    int result;
    int length;
    _sceFsWaitS(0);
    if (g_fSceFsInitialized == 0) {
        func_00237BD8();
    }
    if (func_00237DE0() != 0) {
        func_00237B80();
        return -0x10004;
    }
    FILESLOT *slot = new_iob();
    if (slot == 0) {
        func_00237B80();
        return -0x13;
    }
    int mode = *(int *)((char *)__builtin_next_arg(flags) - 0x30);
    for (length = 0; length < 0x400; length++) {
        if ((request->path[length] = path[length]) == 0) {
            break;
        }
    }
    if (length == 0x400) {
        request->path[0x3FF] = 0;
    }
    int index = slot - g_afileslot;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    request->slotIndex = index;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = "SceStdioOpenSema";
    int semaphore = CreateSema(&param);
    request->semaphore = semaphore;
    request->result = &result;
    request->resultSize = 4;
    if (func_002375E0(g_clientdataFs, 0, 0, &g_abFsRequest, 0x418, g_abFsReply, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    int status = *(int *)((u32)g_abFsReply | 0x20000000);
    func_00237B80();
    if (status == 0) {
        DeleteSema(semaphore);
        return -0xB;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    if (result < 0) {
        WaitSema(D_002C4A88);
        slot->state = 0;
        SignalSema(D_002C4A88);
        return result;
    }
    status = index;
    WaitSema(D_002C4A88);
    slot->descriptor = result;
    slot->state |= flags;
    SignalSema(D_002C4A88);
    return status;
}
}
