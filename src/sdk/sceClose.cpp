// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sema.h"
#include "fileslot.h"
#include "sdk_api.h"
extern "C" {
struct CloseRequest {
    int semaphore;
    int *result;
    int resultSize;
    int descriptor;
    int slotIndex;
};
int CreateSema(SEMAPARAM *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
struct FILESLOT *get_iob(unsigned int index);
extern CloseRequest g_abFsRequest;
extern FILESLOT g_afileslot[32];
extern int g_abFsReply[];
extern u8 g_clientdataFs[];
extern int g_fSceFsInitialized;

int sceClose(int fd) {
    SEMAPARAM param;
    int result;
    CloseRequest *request = &g_abFsRequest;
    FILESLOT *slot = get_iob(fd);
    _sceFsWaitS(1);
    if (g_fSceFsInitialized == 0 || slot == 0 || slot->state == 0) {
        func_00237B80();
        return -9;
    }
    request->descriptor = slot->descriptor;
    request->slotIndex = slot - g_afileslot;
    param.maxCount = 1;
    param.option = "SceStdioCloseSema";
    param.initCount = 0;
    int semaphore = CreateSema(&param);
    request->semaphore = semaphore;
    request->result = &result;
    request->resultSize = 4;
    if (func_002375E0(g_clientdataFs, 1, 0, &g_abFsRequest, 0x14, g_abFsReply, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    slot->state = 0;
    int accepted = *(int *)((u32)g_abFsReply | 0x20000000);
    func_00237B80();
    if (accepted == 0) {
        DeleteSema(semaphore);
        return -0xB;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    if (result < 0) {
        return result;
    }
    return 0;
}
}
