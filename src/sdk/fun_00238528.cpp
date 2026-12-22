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
int CreateSema(SemaParam *param);
int DeleteSema(int semaphore);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int func_002375E0(void *client, int rpcNumber, int mode, void *sendBuffer, int sendSize, void *receiveBuffer, int receiveSize,
                  void *endFunction, void *endParameter, int noRetry);
void func_0023B170(void *address, int size);
FileSlot *func_002376D0(unsigned int index);
int func_00237B50(int request);
void func_00237B80(void);
extern WriteRequest B_0044A680;
extern FileSlot B_0044BB80[32];
extern int B_0044B2C0[];
extern u8 B_0044BD80[];
extern volatile int D_002C49F8[32]; // volatile-ok: pending semaphore table the SIF callback 0x237740 clears
extern int D_002C4A7C;
extern int D_002C4A8C;

int func_00238528(int fd, u8 *buffer, int size) {
    SemaParam param;
    int result;
    WriteRequest *request = &B_0044A680;
    FileSlot *slot = func_002376D0(fd);
    func_00237B50(3);
    if (D_002C4A7C == 0 || slot == 0 || slot->state == 0) {
        func_00237B80();
        return -9;
    }
    int flags = slot->state;
    request->descriptor = slot->descriptor;
    request->slotIndex = slot - B_0044BB80;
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
            if (D_002C49F8[index] == -1) {
                D_002C49F8[index] = request->semaphore;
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
    if (func_002375E0(B_0044BD80, 3, 0, &B_0044A680, 0x30, B_0044B2C0, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    int accepted = *(int *)((u32)B_0044B2C0 | 0x20000000);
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
