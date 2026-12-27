/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DYNTEXT, an entry of the table of texts that are formatted at run time (B_003E1C88, 0x6C entries): InitDynamicTextStatics
   fills it, DrawMovieTextCharacter looks a text id up in it. C++ only. */
#ifndef SLY2_DYNTEXT_H
#define SLY2_DYNTEXT_H
#include "types.h"

struct DYNTEXT {
    /* 0x0 */ s32 id;
    /* 0x4 */ void (*pfnFormat)(char *, s32, s32); /* writes the text: the buffer, arg, the text character's word at 0x8 */
    /* 0x8 */ s32 arg;
};

#define CDYNTEXT 108

#endif
