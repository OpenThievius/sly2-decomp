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
int func_00237BD8(void);
extern IoctlRequest B_0044A680;
extern int *B_0044A648;
extern u8 B_0044B310[][0x440];
extern int B_0044B2C0[];
extern u8 B_0044BD80[];
extern volatile int D_002C49F8[32]; // volatile-ok: pending semaphore table the SIF callback 0x237740 clears
extern int D_002C4A78;
extern int D_002C4A7C;
extern int D_002C4A8C;

int sceIoctl(int handle, int command, void *argument) {
    IoctlRequest *request = &B_0044A680;
    SemaParam param;
    int result;
    int semaphore;
    int accepted;
    int wait = 1; // steered: retail keeps the test of an always-true local before WaitSema; honest best 33
    int index;
    FileSlot *slot = func_002376D0(handle);
    func_00237B50(5);
    B_0044A648 = (int *)argument;
    if (D_002C4A7C == 0) {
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
            if (D_002C49F8[index] != -1) {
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
    func_0023B170(&B_0044A680, 0x420);
    if (func_002375E0(B_0044BD80, 5, 0, &B_0044A680, 0x420, B_0044B2C0, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -0xB;
    }
    accepted = *(int *)((u32)B_0044B2C0 | 0x20000000);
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
