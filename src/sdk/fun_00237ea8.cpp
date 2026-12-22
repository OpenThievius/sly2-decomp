// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct SemaParam {
    int count;
    int maxCount;
    int initCount;
    int waitThreads;
    int attributes;
    const char *option;
};
struct FileSlot {
    int descriptor;
    int state;
    int field_0x8;
    int field_0xC;
};
struct OpenRequest {
    int semaphore;
    int *result;
    int resultSize;
    int flags;
    int mode;
    char path[0x400];
    int slotIndex;
};
int CreateSema(SemaParam *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
FileSlot *func_00237558(void);
int func_00237B50(int request);
void func_00237B80(void);
int func_00237BD8(void);
int func_00237DE0(void);
extern OpenRequest B_0044A680;
extern FileSlot B_0044BB80[32];
extern int B_0044B2C0[];
extern u8 B_0044BD80[];
extern int D_002C4A7C;
extern int D_002C4A88;

int func_00237EA8(const char *path, int flags, ...) {
    OpenRequest *request = &B_0044A680;
    SemaParam param;
    int result;
    FileSlot *slot;
    int semaphore;
    int status;
    int index;
    int mode;
    int length;
    func_00237B50(0);
    if (D_002C4A7C == 0) {
        func_00237BD8();
    }
    if (func_00237DE0() != 0) {
        func_00237B80();
        return -0x10004;
    }
    slot = func_00237558();
    if (slot == 0) {
        func_00237B80();
        return -0x13;
    }
    mode = *(int *)((char *)__builtin_next_arg(flags) - 0x30);
    for (length = 0; length < 0x400; length++) {
        if ((request->path[length] = path[length]) == 0) {
            break;
        }
    }
    if (length == 0x400) {
        request->path[0x3FF] = 0;
    }
    index = slot - B_0044BB80;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    request->slotIndex = index;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = "SceStdioOpenSema";
    semaphore = CreateSema(&param);
    request->semaphore = semaphore;
    request->result = &result;
    request->resultSize = 4;
    if (func_002375E0(B_0044BD80, 0, 0, &B_0044A680, 0x418, B_0044B2C0, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    status = *(int *)((u32)B_0044B2C0 | 0x20000000);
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
