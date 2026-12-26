/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TARGET, what the target lists hold: the target interface (TGTDEF, sw.h) with the list's link behind it. BuildJtTargetList and func_001728B0
   walk the lists; the casts retail makes put the TARGET at 0x190 of one class of object and at 0xE0 of another. C++ only. */
#ifndef SLY2_TARGETLIST_H
#define SLY2_TARGETLIST_H
#include "sw.h"
#include "dl.h"
#include "xfm.h"

struct TARGET : TGTDEF {
    /* 0x24 */ DLE dleTarget;
};

/* the classes before TARGET in each object */
struct BASE190 { u8 unknown_0x0[0x190]; };
struct BASEE0 { u8 unknown_0x0[0xE0]; };
struct BASE130 { u8 unknown_0x0[0x130]; };
struct TGTOBJA : BASE190, TARGET { };
struct TGTOBJB : BASEE0, TARGET { };
struct TGTOBJC : BASE130, TARGET { };

/* The Target object (InitTarget, AddTarget: break-text/InitTarget_file.cpp, which calls its own view of it TARGET), an XFM on the list
   SW::dlTarget: what can be hit or aimed at */
struct TGTXFM : XFM {
    /* 0xE0 */ DLE dleList;      /* AddTarget; CloneTarget keeps it across the clone */
    /* 0xE8 */ u32 grf;          /* the kinds of attack that can take it: InitTarget sets 0x17E; ChooseJtAttackTarget, UpdateBombCustomXps (0x100), BuildJtTargetList (1) */
    /* 0xEC */ f32 field_0xEC;   /* InitTarget sets 25 */
    /* 0xF0 */ s32 fActive;      /* UpdateBombCustomXps skips it while it is 0 */
    /* 0xF4 */ s32 field_0xF4;   /* InitTarget sets -1 */
    u8 unknown_0xF8[0x8];
};
/* its subclass 0x13, which the player can reach for */
struct TGTLO : TGTXFM, TARGET { };
#endif
