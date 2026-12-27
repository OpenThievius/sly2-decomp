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

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void AddGifXyzEntry(GIFS *gifs, int x, int y, s64 z);
void AddPrimBulk__4GIFSiiiUlPP2QW(GIFS *gifs, int prim, int loopCount, int registerCount, u64 registers, QW **data);
}
#endif

#endif
