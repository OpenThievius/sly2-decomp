/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

extern "C" {
struct SemaParam_238138 { int attr; int maxCount; int initCount; int field0C; int field10; const char *name; };
struct Slot { int handle; int state; int field8; int fieldC; };
struct SemaState_238138 { int sema; int *result; int field8; int handle; int index; };
int CreateSema(SemaParam_238138 *);
int DeleteSema(int);
int WaitSema(int);
Slot *func_002376D0(unsigned int);
s32 func_00237B50(void);
void func_00237B80(void);
unsigned int func_002375E0(int, int, int, int, int, int, int, int, int, int);
extern SemaState_238138 B_0044A680;
extern Slot B_0044BB80[];
extern char B_0044B2C0[];
extern char B_0044BD80[];
extern int D_002C4A7C;
extern char D_002AAAC8[];

int sceClose(int fd)
{
    SemaState_238138 *state;
    int semaphore;
    Slot *record;
    SemaParam_238138 param;
    int result;
    int queued;
    int ret;

    state = &B_0044A680;
    record = func_002376D0(fd);
    func_00237B50();
    if (D_002C4A7C == 0 || record == 0 || record->state == 0) {
        func_00237B80();
        return -9;
    }
    state->handle = record->handle;
    state->index = record - B_0044BB80;
    param.initCount = 0;
    param.name = D_002AAAC8;
    param.maxCount = 1;
    semaphore = CreateSema(&param);
    B_0044A680.sema = semaphore;
    state->result = &result;
    state->field8 = 4;
    ret = func_002375E0((int)B_0044BD80, 1, 0, (int)state, 0x14, (int)B_0044B2C0, 4, 0, 0, 0);
    if (ret < 0) {
        DeleteSema(semaphore);
        func_00237B80();
        return -11;
    }
    record->state = 0;
    queued = *(int *)((int)B_0044B2C0 | 0x20000000);
    func_00237B80();
    if (queued == 0) {
        DeleteSema(semaphore);
        return -11;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    int status = result;
    if (status >= 0) return 0;
    return status;
}
}
