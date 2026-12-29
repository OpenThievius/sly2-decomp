// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sema.h"
#include "fileslot.h"
#include "sdk_api.h"
extern "C" {
struct IoctlData {
    u8 bytes[0x400];
};
struct IoctlRequest {
    int semaphore;
    void *result;
    int resultSize;
    int descriptor;
    int command;
    IoctlData data;
    int field_0x414;
    int field_0x418;
    int dataSize;
};
int CreateSema(SEMAPARAM *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
void func_0023B170(void *address, int size);
struct FILESLOT *get_iob(unsigned int index);
extern IoctlRequest g_abFsRequest;
extern int *B_0044A648;
extern u8 B_0044B310[][0x440];
extern int g_abFsReply[];
extern u8 g_clientdataFs[];
extern volatile int g_aidSemaSifFs[32]; // volatile-ok: pending semaphore table the SIF callback 0x237740 clears
extern int D_002C4A78;
extern int g_fSceFsInitialized;
extern int D_002C4A8C;

int sceIoctl(int handle, int command, void *argument) {
    IoctlRequest *request = &g_abFsRequest;
    SEMAPARAM param;
    int result;
    int semaphore;
    int accepted;
    int wait = 1; // steered: retail keeps the test of an always-true local before WaitSema; honest best 33
    int index;
    FILESLOT *slot = get_iob(handle);
    _sceFsWaitS(5);
    B_0044A648 = (int *)argument;
    if (g_fSceFsInitialized == 0) {
        func_00237BD8();
    }
    if (slot == 0 || slot->state == 0) {
        func_00237B80();
        return -9;
    }
    request->field_0x414 = 0;
    request->field_0x418 = 0;
    switch (command) {
    case 1:
        WaitSema(D_002C4A8C);
        for (index = 0; index < 32; index++) {
            if (g_aidSemaSifFs[index] != -1) {
                break;
            }
        }
        if (index == 32) {
            *B_0044A648 = 0;
        } else {
            *B_0044A648 = 1;
        }
        SignalSema(D_002C4A8C);
        func_00237B80();
        return 0;
    case 2:
        *(int *)argument = *(int *)((u32)B_0044B310[D_002C4A78] | 0x20000000);
        func_00237B80();
        return 0;
    case 3:
        *(s64 *)argument = *(s64 *)((u32)B_0044B310[D_002C4A78] | 0x20000000);
        func_00237B80();
        return 0;
    }
    request->descriptor = slot->descriptor;
    request->command = command;
    if (argument == 0) {
        request->dataSize = 0;
    } else {
        request->dataSize = 0x400;
        request->data = *(IoctlData *)argument;
    }
    param.maxCount = 1;
    param.initCount = 0;
    param.option = "SceStdioIoctlSema";
    semaphore = CreateSema(&param);
    request->semaphore = semaphore;
    request->result = &result;
    request->resultSize = 4;
    func_0023B170(&g_abFsRequest, 0x420);
    if (func_002375E0(g_clientdataFs, 5, 0, &g_abFsRequest, 0x420, g_abFsReply, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    accepted = *(int *)((u32)g_abFsReply | 0x20000000);
    func_00237B80();
    if (accepted == 0) {
        DeleteSema(semaphore);
        return -0xB;
    }
    if (wait) {
        WaitSema(semaphore);
    }
    DeleteSema(semaphore);
    return result;
}
}
