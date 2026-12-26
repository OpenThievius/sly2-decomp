/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ASEGEVENTTABLE, the event table of an ASEG as HandleAsegaEventsFF and UpdateAsegaIeaCur read it: a count at 0xA0 and the events at 0xA4
   (asega.h names the two words iea and paea). C++ only. */
#ifndef SLY2_ASEGEVENTTABLE_H
#define SLY2_ASEGEVENTTABLE_H
#include "asega.h"

struct ASEGEVENTTABLE {
    u8 unknown_0x0[0xA0];
    /* 0xA0 */ s32 cea;
    /* 0xA4 */ ASEGEVENT *aea;
};

static inline ASEGEVENTTABLE *PtableOf(ASEGA *pasega) { return (ASEGEVENTTABLE *)pasega->paseg; }
#endif
