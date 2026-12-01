/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JTZAP, the part InitJt starts at JT + 0xDF0 (JT::PvZap, include/jt.h; the struct is in jtzappart.h, which jt.h includes on a
   host, where the part is JT's zap member), and ZAPXP, the contact record its AdjustJtZapNewXp writes. Layouts of what the zap
   part's functions read, nothing more. C++ only. */
#ifndef SLY2_JTZAP_H
#define SLY2_JTZAP_H
#include "jt.h"
#include "so.h"
#include "bytes8.h"
#ifndef __mips__
#include "pmf.h"
#endif
#include "jtzappart.h"

struct ZAPXP {
    /* 0x00 */ u32 grf;          /* func_001A2160 sets bit 0 */
    u8 unknown_0x4[0x30];
    /* 0x34 */ s32 field_0x34;   /* func_001A2160 clears it by state */
    u8 unknown_0x38[0x5C];
    /* 0x94 */ float field_0x94; /* AdjustJtZapNewXp */
    /* 0x98 */ float field_0x98; /* AdjustJtZapNewXp (cleared in states 4 and 12) */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(JTZAP, state, 0x4);
SLY2_OFFSET_CHECK(JTZAP, phealth, 0x10);
SLY2_OFFSET_CHECK(JTZAP, cpoint, 0x14);
SLY2_OFFSET_CHECK(JTZAP, apoint, 0x18);
SLY2_OFFSET_CHECK(JTZAP, ptarget, 0x30);
SLY2_OFFSET_CHECK(JTZAP, tState, 0x8);
SLY2_OFFSET_CHECK(JTZAP, continuation, 0x1C);
SLY2_OFFSET_CHECK(JTZAP, flash, 0x90);
SLY2_OFFSET_CHECK(JTZAP, dtFlash, 0x9C);
SLY2_OFFSET_CHECK(JTZAP, aaseg, 0xA0);
SLY2_OFFSET_CHECK(JTZAP, aasegBase, 0xD4);
SLY2_OFFSET_CHECK(JTZAP, pasegHit, 0x108);
SLY2_OFFSET_CHECK(JTZAP, pasegaHandle, 0x10C);
SLY2_SIZE_CHECK(JTZAP, 0x110);
SLY2_SIZE_CHECK(ZAPPOINT, 0xC);
SLY2_OFFSET_CHECK(ZAPXP, field_0x94, 0x94);
SLY2_OFFSET_CHECK(ZAPXP, field_0x98, 0x98);
#endif
#endif
