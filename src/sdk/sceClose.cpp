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
struct CloseRequest {
    int semaphore;
    int *result;
    int resultSize;
    int descriptor;
    int slotIndex;
};
int CreateSema(SemaParam *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
FileSlot *func_002376D0(unsigned int index);
int func_00237B50(int request);
void func_00237B80(void);
extern CloseRequest B_0044A680;
extern FileSlot B_0044BB80[32];
extern int B_0044B2C0[];
extern u8 B_0044BD80[];
extern int D_002C4A7C;

int sceClose(int fd) {
    SemaParam param;
    int result;
    CloseRequest *request = &B_0044A680;
    FileSlot *slot = func_002376D0(fd);
    func_00237B50(1);
    if (D_002C4A7C == 0 || slot == 0 || slot->state == 0) {
        func_00237B80();
        return -9;
    }
    request->descriptor = slot->descriptor;
    request->slotIndex = slot - B_0044BB80;
    param.maxCount = 1;
    param.option = "SceStdioCloseSema";
    param.initCount = 0;
    int semaphore = CreateSema(&param);
    request->semaphore = semaphore;
    request->result = &result;
    request->resultSize = 4;
    if (func_002375E0(B_0044BD80, 1, 0, &B_0044A680, 0x14, B_0044B2C0, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    slot->state = 0;
    int accepted = *(int *)((u32)B_0044B2C0 | 0x20000000);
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
