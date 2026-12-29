/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ATTACHPOLE, the curve a character holds in attachment kind 3 (ATTACH::ptarget while ATTACH::kind is 3, attach.h; the kind plays ATTACH's
   pasegPole): a CRV with the words HoldJtOnAttach and PresetJtAccelHide read. C++ only. */
#ifndef SLY2_ATTACHPOLE_H
#define SLY2_ATTACHPOLE_H
#include "types.h"
#include "crv.h"

struct ATTACHPOLE : CRV {
    u8 unknown_0x180[0x3C];
    /* 0x1BC */ s32 fSwing;    /* PresetJtAccelHide: the pole takes the speed gravity gives; HoldJtOnAttach then ignores the curve's ends */
    /* 0x1C0 */ f32 speedMax;  /* PresetJtAccelHide: the most that speed is, either way */
    /* 0x1C4 */ f32 gGravity;  /* PresetJtAccelHide: gravity along the curve times this is the speed it goes to */
    /* 0x1C8 */ struct CRV *pcrvSide; /* UpdateAttachMotion: the stick is read against this curve's direction instead of the pole's own */
};
#endif
