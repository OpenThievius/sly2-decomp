// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
#include "jmp.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "vectorquad.h"
#include "so.h"
#include "geom.h"
#include "xp.h"
/* the target of an attach as AddAttachSafePoint reads it: by class 0xC, 0x22 or 0x26 */
struct ATTACHTARGETVIEW { u8 unknown_0x0[0xEC]; int unkEC; u8 unknown_0xF0[0x1C]; float unk10C; u8 unknown_0x110[0x74]; float unk184; u8 unknown_0x188[0x14]; int unk19C; };
static inline ATTACHTARGETVIEW *TargetOf(ATTACH *pattach) { return (ATTACHTARGETVIEW *)pattach->ptarget; }
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" float atan2f(float, float);
extern "C" void AddSafePointOnMember(void *, int, float);
extern "C" void AddSafePointOnGeom(void *plist, GEOM *pgeom, QW pos);
extern "C" void AddAttachSafePoint(ATTACH *pattach)
{
    switch (pattach->kind) {
    case 3:
        if (TargetOf(pattach)->unk19C != 0)
            return;
        AddSafePointOnMember(pattach->pjt->PvPart9E0(), pattach->imember, pattach->value);
        break;
    case 4:
        if (TargetOf(pattach)->unkEC != 0)
            return;
        AddSafePointOnMember(pattach->pjt->PvPart9E0(), pattach->imember, 0.0f);
        break;
    case 0:
    case 13:
        if (FIsBasicDerivedFrom(pattach->ptarget, 0xC)) {
            if (TargetOf(pattach)->unk19C != 0)
                return;
            AddSafePointOnMember(pattach->pjt->PvPart9E0(), pattach->imember, pattach->value);
        } else if (FIsBasicDerivedFrom(pattach->ptarget, 0x26)) {
            if (TargetOf(pattach)->unkEC != 0)
                return;
            AddSafePointOnMember(pattach->pjt->PvPart9E0(), pattach->imember, 0.0f);
        } else {
            float scale;
            if (FIsBasicDerivedFrom(pattach->ptarget, 0x22)) {
                if (TargetOf(pattach)->unkEC != 0)
                    return;
                scale = TargetOf(pattach)->unk10C;
            } else {
                scale = TargetOf(pattach)->unk184;
            }
            QW posPlayer = PosLoWorld(pattach->pjt);
            QW posTarget = PosLoWorld(pattach->ptarget);
            VECTORQUAD dpos;
            dpos.q = VectorSub(posPlayer, posTarget);
            float angle = atan2f(dpos.v.y, dpos.v.x) * scale;
            AddSafePointOnMember(pattach->pjt->PvPart9E0(), pattach->imember, angle);
        }
        break;
    default: {
        XP *pxp = (XP *)pattach->pjt->psoSurface;
        if (pxp && pxp->vecNormal.z > 0.7f && !(pxp->axpd[1].pso->grfso & 0x20000000UL) && pattach->pjt->field_0x108C == 0)
            AddSafePointOnGeom(pattach->pjt->PvPart9E0(), pxp->axpd[1].pgeom, pxp->axpd[1].posConv);
        break;
    }
    }
}
