/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DYSH: a gadget object which can attach to a guard. SetDyshState uses the position
   reference, attached guard and link at the end of the object. */
#ifndef SLY2_DYSH_H
#define SLY2_DYSH_H
#include "gadgetobj.h"
#include "xa.h"
struct STEPGUARD;
struct DYSH : GADGETOBJ {
    u8 unknown_0x1A8[8];
    /* 0x1B0 */ LO *ploPos;
    /* 0x1B4 */ STEPGUARD *pguard;
    /* 0x1B8 */ XA xa;
};
#ifdef __mips__
typedef char check_DYSH_pos[((unsigned int)&((DYSH *)0)->ploPos == 0x1B0) ? 1 : -1];
typedef char check_DYSH_xa[((unsigned int)&((DYSH *)0)->xa == 0x1B8) ? 1 : -1];
#endif
#endif
