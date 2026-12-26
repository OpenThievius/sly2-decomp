/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TARGET, what the target lists hold: the target interface (TGTDEF, sw.h) with the list's link behind it. BuildJtTargetList and func_001728B0
   walk the lists; the casts retail makes put the TARGET at 0x190 of one class of object and at 0xE0 of another. C++ only. */
#ifndef SLY2_TARGETLIST_H
#define SLY2_TARGETLIST_H
#include "sw.h"
#include "dl.h"

struct TARGET : TGTDEF {
    /* 0x24 */ DLE dleTarget;
};

/* the classes before TARGET in each object */
struct BASE190 { u8 unknown_0x0[0x190]; };
struct BASEE0 { u8 unknown_0x0[0xE0]; };
struct TGTOBJA : BASE190, TARGET { };
struct TGTOBJB : BASEE0, TARGET { };
#endif
