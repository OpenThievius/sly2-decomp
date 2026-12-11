// SPDX-License-Identifier: GPL-3.0-or-later
#include "threadids.h"
#include "types.h"

#include "memcard.h"
struct THREADPARAM { int attr; void *entry; void *stack; int stackSize; void *gp; int priority; int pad[6]; };
extern "C" void SetMemcardThreadHighPrio__FP7MEMCARD(MEMCARD *);
extern "C" void MemcardThreadMain();
extern "C" int CreateThread(THREADPARAM *);
extern "C" void func_002355E0(int, MEMCARD *);
void *memset(void *, int, unsigned int);
extern char B_002E2080[], B_002E5270[];

void CreateMemcardThread__FP7MEMCARDii(MEMCARD *card, MCPMFARG pmfArg)
{
#ifdef __mips__
    s64 pmf;
    MCPMF unused;
    THREADPARAM param;
    pmf = pmfArg;
#else
    struct F { THREADPARAM param; } f;
#endif
    SetMemcardThreadHighPrio__FP7MEMCARD(card);
#ifdef __mips__
    card->pmf = *(MCPMF *)&pmf;
#else
    card->pmf = *pmfArg;
#endif
    card->busy = 0x21;
    memset(&param, 0, 0x30);
    param.entry = (void *)MemcardThreadMain;
    param.stack = B_002E2080;
    param.stackSize = 0x4000;
    param.gp = B_002E5270;
    param.priority = 3;
    int id = CreateThread(&param);
    card->threadId = id;
    B_004425D0.memcard = id;
    func_002355E0(card->threadId, card);
}
