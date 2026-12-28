/* SPDX-License-Identifier: GPL-3.0-or-later */
/* THREADIDS: the thread ids the start-up code keeps, one word each in a run at retail's 0x4425D0 (g_threadids). Several sources named a word of it as a global of
   its own (B_004425D4, B_004425D8, B_004425DC, g_threadids[4]); at retail they are one object, and on a host each name is its own object, so StartupFrame started the
   render thread with the id of a variable nobody had written (the port's whole-game run, 2026-12-01). C and C++. */
#ifndef SLY2_THREADIDS_H
#define SLY2_THREADIDS_H
#include "types.h"

struct THREADIDS {
    /* 0x00 */ s32 startup;     /* StartupThread: the thread that runs main */
    /* 0x04 */ s32 render;      /* StartupThread stores the render thread's id; StartupFrame starts it (FrameRenderLoop) */
    /* 0x08 */ s32 memcard;     /* CreateMemcardThread stores it, MemcardThreadMain and func_001AA978 reset it to -1 */
    /* 0x0C */ s32 mpegDisplay; /* StartMpegDisplayThread: MpegDisplayThread */
    /* 0x10 */ s32 logo;        /* InitLoadingLogoThread: LoadingLogoThread */
};

#ifdef __cplusplus
extern "C" THREADIDS g_threadids;
#else
extern struct THREADIDS g_threadids;
#endif
#endif
