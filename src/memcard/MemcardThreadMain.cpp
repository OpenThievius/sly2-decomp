// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcard.h"
#include "threadids.h"
extern "C" {
extern void ExitDeleteThread();
extern int SignalSema(int);
extern int WaitSema(int);
extern void *memset(void *, int, unsigned);
extern char g_save[];

/* The card thread: runs the job (a member function of the SAVE at g_save), keeps its result in busy and ends. */
void MemcardThreadMain(MEMCARD *card) {
    WaitSema(card->semaphoreId);
    card->busy = card->pmf.pfn(card->pmf.delta + g_save);
    memset(&card->pmf, 0, sizeof card->pmf);
    card->threadId = -1;
    g_threadids.memcard = -1;
    SignalSema(card->semaphoreId);
    ExitDeleteThread();
}

}
