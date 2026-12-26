/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STRINGTABLE, a table of strings by id: PchzFromStringTable looks one up, StaticInitMpeg fills PAL's own one for the movies' subtitles
   (its entries and the buffer they are read into). C and C++. */
#ifndef SLY2_STRINGTABLE_H
#define SLY2_STRINGTABLE_H
#include "types.h"
struct STRINGENTRY {
    /* 0x0 */ s32 id;
    /* 0x4 */ char *pch;
};
struct STRINGTABLE {
    /* 0x0 */ s32 count;
    /* 0x4 */ struct STRINGENTRY *entries;
    /* 0x8 */ s32 bufferSize;
    /* 0xC */ char *buffer;
};
#endif
