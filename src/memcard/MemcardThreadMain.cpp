// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcard.h"
#include "threadids.h"
extern "C" {
extern void ExitDeleteThread();
extern int SignalSema(int);
extern int WaitSema(int);
extern void *memset(void *, int, unsigned);
extern char B_002E65E0[];

/* The card thread: runs the job (a member function of the SAVE at B_002E65E0), keeps its result in busy and ends. */
void MemcardThreadMain(MEMCARD *card) {
    WaitSema(card->semaphoreId);
    card->busy = card->pmf.pfn(card->pmf.delta + B_002E65E0);
    memset(&card->pmf, 0, sizeof card->pmf);
    card->threadId = -1;
    B_004425D0.memcard = -1;
    SignalSema(card->semaphoreId);
    ExitDeleteThread();
}

}
