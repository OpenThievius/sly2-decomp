// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

#include "memcard.h"
struct THREADPARAM { int attr; void *entry; void *stack; int stackSize; void *gp; int priority; int pad[6]; };
extern "C" void SetMemcardThreadHighPrio__FP7MEMCARD(MEMCARD *);
extern "C" void MemcardThreadMain();
extern "C" int CreateThread(THREADPARAM *);
extern "C" void func_002355E0(int, MEMCARD *);
void *memset(void *, int, unsigned int);
extern char B_002E2080[], B_002E5270[];
extern int B_004425D8;

void CreateMemcardThread__FP7MEMCARDii(MEMCARD *card, MCPMFARG pmfArg)
{
#ifdef __mips__
    struct F { s64 pmf; s64 pad; THREADPARAM param; } f;
    f.pmf = pmfArg;
#else
    struct F { THREADPARAM param; } f;
#endif
    SetMemcardThreadHighPrio__FP7MEMCARD(card);
#ifdef __mips__
    card->pmf = *(MCPMF *)&f.pmf;
#else
    card->pmf = *pmfArg;
#endif
    card->busy = 0x21;
    memset(&f.param, 0, 0x30);
    f.param.entry = (void *)MemcardThreadMain;
    f.param.stack = B_002E2080;
    f.param.stackSize = 0x4000;
    f.param.gp = B_002E5270;
    f.param.priority = 3;
    int id = CreateThread(&f.param);
    card->threadId = id;
    char *pb = (char *)&B_004425D8; *(int *)pb = id;
    func_002355E0(card->threadId, card);
}
