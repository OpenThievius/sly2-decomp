/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BOOTQ, the boot queue the title flow works through: a count of entries, sixteen 0x1C-byte entries, and the index of the
   next one to run (readers: FBootQueueHasEntries compares the two, StartBootQueue clears both, RunNextBootQueueEntry takes
   aentry[iEntryNext++]). C and C++. */
#ifndef SLY2_BOOTQ_H
#define SLY2_BOOTQ_H
#include "types.h"
/* What a queued boot step does; the words after BOOTENTRY::kind are read per kind by RunNextBootQueueEntry. */
enum BOOTK {
    BOOTK_Movie = 0,
    BOOTK_SkippableMovie = 1,
    BOOTK_Transition = 2,
    BOOTK_RestartAtTask = 3,
    BOOTK_CardMenu = 5
};
/* One queued boot step. */
struct BOOTENTRY {
    /* 0x00 */ s32 kind;
    /* 0x04 */ struct MOVIE *pmovie; /* the movie kinds */
    /* 0x08 */ void *plevel;       /* transition: the target level record */
    /* 0x0C */ s32 spawnId;        /* transition: RequestTransition's spawn id */
    /* 0x10 */ s32 grfTransition;  /* transition: RequestTransition's flags */
    /* 0x14 */ s32 levelRestart;   /* restart: the level record RestartAtTaskOid loads when it finds no task */
    /* 0x18 */ s32 oidRestart;     /* restart: the task's object id */
};
struct BOOTQ {
    /* 0x000 */ s32 cEntry;
    /* 0x004 */ struct BOOTENTRY aentry[16]; /* readers: RunNextBootQueueEntry takes aentry[iEntryNext++]; PentryAddBootQueue takes the next free one (a static dummy when full) and stores kind */
    /* 0x1C4 */ s32 iEntryNext;
};
#endif
