// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bootq.h"
#include "cmpeg.h"
#include "memcardmenu.h"
#include "job.h"
struct SW;
extern SW B_003DD490;
extern CMpeg B_002F66B0;
extern char B_002DEB30;
extern MEMCARDMENU B_002E6550;
extern char D_002BFCA0;
extern "C" {
s32 FBootQueueHasEntries(struct BOOTQ *pbootq);
void QueueMovie(CMpeg *mpeg, const MOVIE *movie);
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void RestartAtTaskOid(void *, int, int);
void SetMemoryCardDisplayMode(MEMCARDMENU *, int);
}
extern "C" void RunNextBootQueueEntry(BOOTQ *pbq)
{
    if (!FBootQueueHasEntries(pbq))
        return;
    BOOTENTRY *pentry = &pbq->aentry[pbq->iEntryNext++];
    switch (pentry->kind) {
    case BOOTK_Movie:
    case BOOTK_SkippableMovie: {
        CMpeg *pmpeg = &B_002F66B0;
        QueueMovie(pmpeg, pentry->pmovie);
        if (pentry->kind == BOOTK_SkippableMovie)
            pmpeg->fSkippable = pentry->kind;
        RequestTransition(&B_003DD490, &D_002BFCA0, OID_SPAWN_DEFAULT, -1, 0, -1);
        break;
    }
    case BOOTK_Transition:
        RequestTransition(&B_003DD490, pentry->plevel, pentry->spawnId, -1, pentry->grfTransition, 0x30A);
        break;
    case BOOTK_RestartAtTask:
        RestartAtTaskOid(&B_002DEB30, pentry->levelRestart, pentry->oidRestart);
        break;
    case BOOTK_CardMenu:
        if (B_002E6550.phase == 0)
            SetMemoryCardDisplayMode(&B_002E6550, 1);
        RunNextBootQueueEntry(pbq);
        break;
    }
}
