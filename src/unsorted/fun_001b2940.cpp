#include "sly2.h"
#include "threadids.h"
struct ThreadParam {
    int attr;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int priority;
    s32 unknown_0x18[6];
};
extern "C" int NewSema(int, int);
extern "C" int CreateThread(ThreadParam *);
extern "C" void func_002355E0(int, int);
extern "C" void MpegDisplayThread(void *);
struct MPEGSTATE { u8 unknown_0x0[0x114]; s32 a114; u8 unknown_0x118[0x23C - 0x118]; s32 sema; };
extern MPEGSTATE B_002F66B0;
extern char B_002E5270[];
extern char B_002F6900[];
void func_001B2940()
{
    ThreadParam param;
    B_002F66B0.sema = NewSema(0, 1);
    B_002F66B0.a114 = 0;
    memset(&param, 0, 0x30);
    param.entry = MpegDisplayThread;
    param.stack = B_002F6900;
    param.stackSize = 0x1000;
    param.gpReg = B_002E5270;
    param.priority = 2;
    B_004425D0.mpegDisplay = CreateThread(&param);
    func_002355E0(B_004425D0.mpegDisplay, 0);
}
