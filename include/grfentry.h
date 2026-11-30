/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GRFENTRY, an entry of the world's table at 0x3F14 (include/sw.h SW::agrfentry): flags and an object. LO::pgrfentry points at one once
   AddSwGrfEntry has entered the object in the table (include/lo.h); the sources that set a flag through it include this header and not
   all of sw.h. C++ only. */
#ifndef SLY2_GRFENTRY_H
#define SLY2_GRFENTRY_H
#include "types.h"

/* An entry of the world's table at 0x3F14: flags and an object (AddSwGrfEntry adds one; SolveSw and func_001CDA80 walk them and
   call LO slots 17 and 19 on the object). */
struct GRFENTRY {
    u32 grf;
    struct LO *plo;
};
#endif
