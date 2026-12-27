// SPDX-License-Identifier: GPL-3.0-or-later
#include "bootq.h"
#include "episodedesc.h"
/* the transition flags of the boot queue's level entry: PAL sets one more bit */
#ifdef VERSION_EU
#define BOOT_LEVEL_GRF 0x101
#else
#define BOOT_LEVEL_GRF 1
#endif
struct MOVIE;
extern "C" {
void AddBootQueueCardCheck(void* pbootq);
void AddBootQueueLevel(BOOTQ *, EPISODEDESC *, s32, s32);
void AddBootQueueMovie(BOOTQ *, MOVIE *);
void RunNextBootQueueEntry(BOOTQ *);
extern MOVIE RO_002A3868;
extern EPISODEDESC RO_002A38A8;

void StartBootQueue(BOOTQ *pbq) {
    pbq->cEntry = 0;
    pbq->iEntryNext = 0;
    AddBootQueueMovie(pbq, &RO_002A3868);
    AddBootQueueCardCheck(pbq);
    AddBootQueueLevel(pbq, &RO_002A38A8, 0x189, BOOT_LEVEL_GRF);
    RunNextBootQueueEntry(pbq);
}

}
