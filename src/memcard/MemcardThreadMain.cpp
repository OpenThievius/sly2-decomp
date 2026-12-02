#include "memcard.h"
#include "threadids.h"
extern "C" {
extern void ExitDeleteThread();
extern int SignalSema(int);
extern int WaitSema(int);
extern void *memset(void *, int, unsigned);
extern char B_002E65E0[];

void MemcardThreadMain(MEMCARD *card) {
    WaitSema(card->semaphoreId);
    card->busy = card->pmf.pfn(card->pmf.delta + B_002E65E0);
    memset(&card->pmf, 0, sizeof card->pmf);
    card->threadId = -1;
    B_004425D0.memcard = -1;
    SignalSema(*(int *)card);
    ExitDeleteThread();
}

}
