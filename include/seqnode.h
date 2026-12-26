/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SEQNODE, a node of a running sequence (JT::pseqnode while one drives the player). Its slots 1 and 2 are Seqnode_AddRef and Seqnode_Release
   (src/stepguard-jsg/AddJsgContext_file.cpp, whose own SEQNODE names the other fields). C++ only. */
#ifndef SLY2_SEQNODE_H
#define SLY2_SEQNODE_H
#include "lo.h"

struct SEQNODE : BASIC {
    /* 0x10 */ s32 cref;       /* the reference count: Seqnode_AddRef, Seqnode_Release */
    u8 unknown_0x14[0x2C];
    /* 0x40 */ s32 *precDrive; /* SetSeqnodeDrive: the drive record, whose first word is its kind; func_00143DE8 and func_00144640 test it */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(SEQNODE, cref, 0x10);
SLY2_OFFSET_CHECK(SEQNODE, precDrive, 0x40);
#endif
#endif
