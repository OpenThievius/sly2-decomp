/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"
struct VT_142340 { u8 unknown_0x0[0x2C0]; short delta; short unused; void (*fn)(void *, int); };
struct JTVIEW { u8 unknown_0x0[0xC]; VT_142340 *vt; };
struct ATTACH;
extern "C" void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
extern "C" void SetJtAttach9(JT *pjt, LO *ptarget) {
    if (ptarget != 0) {
        StartAttach((ATTACH *)pjt->PvAttach(), 9, ptarget, 0);
    } else if (pjt->attachKind == 9) {
        VT_142340 *vt = ((JTVIEW *)pjt)->vt;
        /* JT::SetMode */
        vt->fn((char *)pjt + vt->delta, 0);
    }
}
