/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The game's save data, one static blob at 0x3D4A60 (B_003D4A60): the SAVEDATA of memcard.h (0x5408 bytes). Retail passes its address to
   the save-variable readers (RefGetGameSaveValue, PvFindSaveVar, NPercentCompleteSaveData, ApplyOptionsFromSave) and SnapshotSaveData
   copies it whole. Sources used to declare it as SAVE, GS, int, int[] or char[] by hand; one declaration here, C and C++. */
#ifndef SLY2_GAMESAVE_H
#define SLY2_GAMESAVE_H
#include "memcard.h"

#ifdef __cplusplus
extern "C" SAVEDATA B_003D4A60;
#else
extern SAVEDATA B_003D4A60;
#endif
#endif
