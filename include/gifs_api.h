/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_GIFS_API_H
#define SLY2_GIFS_API_H
#include "types.h"

struct GIFS;

extern "C" {
void AddGifImageTag(GIFS *gifs, s32 quadwordCount);
void AddGifUvEntry(GIFS *gifs, s32 u, s32 v);
void BeginGifRegListTag(GIFS *gifs, s32 registerCount, u64 registers);
void PackXYZF__4GIFSiiii(GIFS *gifs, s32 x, s32 y, s32 z, s32 fog);
}

#endif
