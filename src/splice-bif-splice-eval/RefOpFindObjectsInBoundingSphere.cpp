// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
#include "stackframe.h"
struct CFrame;
struct GEOM;
struct SO;
extern SW B_003DD490;
extern "C" {
void IntersectSwBoundingSphere(SW *, QW, int (*)(void *, GEOM *), void *, int *, float, GEOM ***);
void ExtractUniqueSosFromGeoms(int cgeom, GEOM **ageom, int *pcso, SO ***papso);
CRef RefFromAplo(int, LO **);
CRef *CopyScriptValue(CRef *, CRef *);
}
extern "C" CRef *RefOpFindObjectsInBoundingSphere(CRef *pret, int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    CSTACKFRAME frame;
    int cgeom;
    GEOM **ageom;
    int cso;
    SO **apso;
    refResult.m_tagk = TAGK_Nil;
    float radius;
    if (aref[1].m_tagk == TAGK_S32)
        radius = (float)aref[1].m_tag.m_n;
    else
        radius = aref[1].m_tag.m_g;
    CStackFrame_Construct(&frame);
    IntersectSwBoundingSphere(&B_003DD490, *(QW *)aref[0].m_tag.m_pvector, 0, 0, &cgeom, radius, &ageom);
    ExtractUniqueSosFromGeoms(cgeom, ageom, &cso, &apso);
    {
        CRef refList = RefFromAplo(cso, (LO **)apso);
        refResult = refList;
    }
    CopyScriptValue(pret, &refResult);
    CStackFrame_Destructor(&frame, 2);
    return pret;
}
