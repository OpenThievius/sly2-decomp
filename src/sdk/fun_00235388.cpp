#include "types.h"
#include "sema.h"
extern "C" {
struct ThreadParam_235388 { int attr; void *entry; void *stack; int stackSize; void *gp; int initPriority; u8 unknown_0x18[8]; const char *name; };
struct Pair_235388 { int first; int second; };
int CreateSema(SEMAPARAM *);
int CreateThread(ThreadParam_235388 *);
void DeleteSema(int);
int GetThreadId(void);
void ChangeThreadPriority(int, int);
int func_002355E0(int, Pair_235388 *);
void topThread(struct ThreadRequestQueue *queue);
extern char B_002E5270[];
extern char g_abStackTopThread[];
extern int g_idSemaTopThread;
extern Pair_235388 B_00448948;
extern int g_idThreadTop;
int func_00235388(void) {
    ThreadParam_235388 thread;
    SEMAPARAM sema;
    if (g_idThreadTop > 0) {
        return -1;
    }
    sema.maxCount = 0xFF;
    sema.initCount = 0;
    sema.option = "SceKerneltopThread";
    g_idSemaTopThread = CreateSema(&sema);
    if (g_idSemaTopThread < 0) {
        return -1;
    }
    thread.entry = (void *)topThread;
    thread.stack = g_abStackTopThread;
    thread.stackSize = 0x400;
    thread.gp = B_002E5270;
    thread.initPriority = 0;
    thread.name = "SceKerneltopThread";
    g_idThreadTop = CreateThread(&thread);
    if (g_idThreadTop < 0) {
        DeleteSema(g_idSemaTopThread);
        return -1;
    }
    B_00448948.first = 0;
    B_00448948.second = 0;
    func_002355E0(g_idThreadTop, &B_00448948);
    ChangeThreadPriority(GetThreadId(), 1);
    return g_idThreadTop;
}
}
