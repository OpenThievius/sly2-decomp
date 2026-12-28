/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A movie's subtitle (src/missile-mpeg/, src/mpeg/). C and C++. */
#ifndef SLY2_MOVIESUBTITLE_H
#define SLY2_MOVIESUBTITLE_H
#include "types.h"
#include "lm.h"

/* the subtitle of a movie: the text to show and when, in seconds from the last picture (DrawMpegFrame, MpegDisplayThread) */
struct MOVIESUBTITLE {
    /* 0x0 */ struct MOVIE *pmovie;
    /* 0x4 */ s32 stringId;
    /* 0x8 */ struct LM lm;
};

#if defined(__mips__)
typedef char check_MOVIESUBTITLE_size[(sizeof(struct MOVIESUBTITLE) == 0x10) ? 1 : -1];
#endif
#endif
