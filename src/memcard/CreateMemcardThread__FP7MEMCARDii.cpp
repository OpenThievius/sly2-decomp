// SPDX-License-Identifier: GPL-3.0-or-later
#include "threadids.h"
#include "types.h"
#include "memcard.h"
struct THREADPARAM {
    int attributes;
    void *entry;
    void *stack;
    int stackSize;
    void *globalPointer;
    int priority;
    int unknown_0x18[6];
};

#define MEMCARD_THREAD_STACK_SIZE 0x4000
#define MEMCARD_THREAD_PRIORITY 3
/* the game's card result codes (McErrorFromResult) */
enum {
    MEMORY_CARD_SYNC_RUNNING = 0x21
};

extern "C" void SetMemcardThreadHighPrio__FP7MEMCARD(MEMCARD *);
extern "C" void MemcardThreadMain();
extern "C" int CreateThread(THREADPARAM *);
extern "C" int func_002355E0(int, MEMCARD *);
void *memset(void *, int, unsigned int);
extern char B_002E2080[], B_002E5270[];

/* Runs a member function of the SAVE (startCallback) on the card thread, once the thread's previous job has ended. */
void CreateMemcardThread__FP7MEMCARDii(MEMCARD *card, MCPMFARG startCallback)
{
#ifdef __mips__
    MCPMF callback;
    THREADPARAM param;
    *(s64 *)&callback = startCallback;
#else
    struct F { THREADPARAM param; } f;
#endif
    SetMemcardThreadHighPrio__FP7MEMCARD(card);
#ifdef __mips__
    card->pmf = callback;
#else
    card->pmf = *startCallback;
#endif
    card->busy = MEMORY_CARD_SYNC_RUNNING;
    memset(&param, 0, sizeof(param));
    param.entry = (void *)MemcardThreadMain;
    param.stack = B_002E2080;
    param.stackSize = MEMCARD_THREAD_STACK_SIZE;
    param.globalPointer = B_002E5270;
    param.priority = MEMCARD_THREAD_PRIORITY;
    int threadId = CreateThread(&param);
    card->threadId = threadId;
    B_004425D0.memcard = threadId;
    func_002355E0(card->threadId, card);
}
