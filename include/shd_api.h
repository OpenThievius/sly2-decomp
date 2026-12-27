/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SHD_API_H
#define SLY2_SHD_API_H
#include "types.h"

struct CLUT;
struct GIFS;

extern "C" {
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *palette, s32 block, GIFS *gifs);
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct TEX;

extern "C" {
u64 func_001EA6C8(TEX *ptex, int iframe, int ipalette);
}
#endif

#endif
