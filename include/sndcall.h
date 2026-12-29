/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The sound client's deferred callback (src/sdk/snd_FlushSoundCommands.cpp): a function and the 64-bit argument it takes after
   the id the IOP's answer carries. g_apSndCallTable holds one table of them per command batch, g_pfnSndPendingCallback and g_idSndPendingCallback a single pending
   one. C and C++. */
#ifndef SLY2_SNDCALL_H
#define SLY2_SNDCALL_H
#include "types.h"

typedef void (*SndCallback)(int, s64);

typedef struct SndCall {
    SndCallback function;
    s64 argument;
} SndCall;
#endif
