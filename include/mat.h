/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MAT, the material a shader names (SHD::pmat, the entry of B_003DD004 that LoadShdFromBrx reads) and a glob holds one of
   (GLOBI::pmat, LoadGlobFromBrx: apSub[isub]). Its first 0x10 bytes are a BASIC's (the vtable pointer sits at 0xC, as in
   lo.h), so it derives from BASIC; whether it is a LO is not known (it has no LO fields in the readers below), so it stops
   at BASIC. Only LoadGlobFromBrx (nonmatching draft, new_167320) reads it: the layout is that one reader's.
   C++ only. */
#ifndef SLY2_MAT_H
#define SLY2_MAT_H
#ifndef __cplusplus
#error "mat.h declares a C++ class"
#endif
#include "lo.h"

struct MAT : BASIC {
    u8 unknown_0x10[0x10];
    /* 0x20 */ s32 grf;               /* LoadGlobFromBrx: bit 1 sets 0x10 and bit 2 sets 8 in the submesh's grf */
    u8 unknown_0x24[0x20];
    /* 0x44 */ s32 cqwDetach;         /* LoadGlobFromBrx writes it last (the quadword count of the detached part) */
    /* 0x48 */ s32 qwTo;              /* LoadGlobFromBrx writes it last (where the detached part goes) */
    /* 7 to 9: unknown (BASIC's family would name them Init, Add, Remove; not shown for a MAT) */
    virtual void Slot7() SLY2_HOST_TRAP
    virtual void Slot8() SLY2_HOST_TRAP
    virtual void Slot9() SLY2_HOST_TRAP
    /* 10: LoadGlobFromBrx calls it (vtable entry at +0x50, delta then function) and keeps the material only when it answers
       non-zero: an "is it usable" test, the one read at both the glob's and the shader's material */
    virtual int FUsable() SLY2_HOST_TRAP
};

#ifdef __mips__
SLY2_OFFSET_CHECK(MAT, grf, 0x20);
SLY2_OFFSET_CHECK(MAT, cqwDetach, 0x44);
SLY2_OFFSET_CHECK(MAT, qwTo, 0x48);
#endif

#endif
