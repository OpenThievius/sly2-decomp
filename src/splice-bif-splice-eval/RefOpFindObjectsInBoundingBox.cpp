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
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, void *), void *, int *, GEOM ***);
void ExtractUniqueSosFromGeoms(int cgeom, GEOM **ageom, int *pcso, SO ***papso);
CRef RefFromAplo(int, LO **);
CRef *CopyScriptValue(CRef *, CRef *);
}
extern "C" CRef *RefOpFindObjectsInBoundingBox(CRef *pret, int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    CSTACKFRAME frame;
    int cgeom;
    GEOM **ageom;
    int cso;
    SO **apso;
    refResult.m_tagk = TAGK_Nil;
    CStackFrame_Construct(&frame);
    bevy_camera_follow_push_out(&B_003DD490, *(QW *)aref[0].m_tag.m_pvector, *(QW *)aref[1].m_tag.m_pvector, 0, 0, &cgeom, &ageom);
    ExtractUniqueSosFromGeoms(cgeom, ageom, &cso, &apso);
    {
        CRef refList = RefFromAplo(cso, (LO **)apso);
        refResult = refList;
    }
    CopyScriptValue(pret, &refResult);
    CStackFrame_Destructor(&frame, 2);
    return pret;
}
