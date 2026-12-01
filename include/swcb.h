/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A queued callback of the world (SW::pcbFirst, built by QueueSwCallback, read by UpdateSwCallbacks, CancelSwCallbacks and QueueSwCallbackOnce).
   Retail's entry is 0x14 bytes: the object (4), the pointer to member function (8, PMF), its argument (4) and the next link at 0x10. Each
   matched source declares the entry it reads itself. On a host (no `__mips__`) the object and link are pointers and the PMF is 16 bytes, so
   the entry, the slot size and the link offset come from here; Sw_Construct sizes the slot heap and the list with CB_SIZE and CB_NEXT_OFFSET. */
#ifndef SLY2_SWCB_H
#define SLY2_SWCB_H
#include "pmf.h"
#include "pmfarg.h"

#ifdef __mips__
#define CB_SIZE 0x14
#define CB_NEXT_OFFSET 0x10
#else
struct CB {
    void *plo;
    PMF pmf;
    s32 nArg;
    struct CB *pnext;
};
#define CB_SIZE ((int)sizeof(struct CB))
#define CB_NEXT_OFFSET ((int)__builtin_offsetof(struct CB, pnext))
#endif

#endif
