// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sema.h"
#include "fileslot.h"
#include "sdk_api.h"
extern "C" {
struct WriteRequest {
    int semaphore;
    int *result;
    int resultSize;
    int descriptor;
    u8 *buffer;
    int size;
    int headSize;
    u8 head[0x10];
    int slotIndex;
};
int CreateSema(SEMAPARAM *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
void func_0023B170(void *address, int size);
struct FILESLOT *get_iob(unsigned int index);
extern WriteRequest g_abFsRequest;
extern FILESLOT g_afileslot[32];
extern int g_abFsReply[];
extern u8 g_clientdataFs[];
extern volatile int g_aidSemaSifFs[32]; // volatile-ok: pending semaphore table the SIF callback 0x237740 clears
extern int g_fSceFsInitialized;
extern int D_002C4A8C;

int func_00238528(int fd, u8 *buffer, int size) {
    SEMAPARAM param;
    int result;
    WriteRequest *request = &g_abFsRequest;
    FILESLOT *slot = get_iob(fd);
    _sceFsWaitS(3);
    if (g_fSceFsInitialized == 0 || slot == 0 || slot->state == 0) {
        func_00237B80();
        return -9;
    }
    int flags = slot->state;
    request->descriptor = slot->descriptor;
    request->slotIndex = slot - g_afileslot;
    param.maxCount = 1;
    param.option = "SceStdioWriteSema";
    request->size = size;
    request->buffer = buffer;
    param.initCount = 0;
    int semaphore = CreateSema(&param);
    request->result = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (flags & 0x8000) {
        WaitSema(D_002C4A8C);
        for (int index = 0; index < 32; index++) {
            if (g_aidSemaSifFs[index] == -1) {
                g_aidSemaSifFs[index] = request->semaphore;
                request->semaphore = -request->semaphore;
                break;
            }
        }
        SignalSema(D_002C4A8C);
    }
    int headSize;
    if (((u32)buffer & 0xF) == 0) {
        headSize = 0;
    } else {
        headSize = (((u32)buffer >> 4) << 4) + 0x10 - (u32)buffer;
    }
    if (size < headSize) {
        headSize = size;
    }
    if (!(flags & 0x20000000)) {
        func_0023B170(buffer, size);
    }
    buffer = (u8 *)((u32)buffer | 0x20000000);
    request->headSize = headSize;
    for (int position = 0; position < headSize; position++) {
        request->head[position] = buffer[position];
    }
    if (func_002375E0(g_clientdataFs, 3, 0, &g_abFsRequest, 0x30, g_abFsReply, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    int accepted = *(int *)((u32)g_abFsReply | 0x20000000);
    func_00237B80();
    if (accepted == 0) {
        DeleteSema(semaphore);
        return -0xB;
    }
    if (flags & 0x8000) {
        DeleteSema(semaphore);
        return 0;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}
}
