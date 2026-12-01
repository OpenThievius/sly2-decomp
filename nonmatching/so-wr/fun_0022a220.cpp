// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "alloc.h"
#include "cm.h"
#include "geom.h"
#include "sw.h"
union VU_SCALE { QW q; VECTOR v; };
struct PLANE { QW plane; };
struct PLN { QW plane; struct EDGE *pedge; s32 reserved; s32 grf; s32 pad; };
struct EDGE { u16 ipos0; u16 ipos1; u16 iplnSelf; u16 iplnOther; EDGE *pedgeNext; };
struct BSP { BSP *pbspNeg; BSP *pbspPos; PLN *ppln; };
struct BSPC { s32 unknown0; s32 unknown4; s32 cbsp; BSP *absp; };
struct POLY { s32 unknown0; QW *apos; s32 unknown8; PLN *apln; };
struct MARKER {
    u8 unknown_0x0[0x168];
    void *palo;
    u8 unknown_0x16C[0xC];
    s32 cActivate;
    s32 fValid;
    float dz;
};
extern "C" {
QW PosLoWorld(void *);
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, GEOM ***);
s32 bevy_physics_point_118d08(BSP *, BSP *, s32, QW *, s32 *, PLN ***);
void func_002564C0(void *);
int func_0014F030(void *, void *);
extern SW B_003DD490;
extern QW g_2a2dc0;
extern u32 D_002C4490;
}
void BuildPlane(PLANE *, QW, QW, QW);
void InitPlaneFromNormalPos(PLANE *, QW, QW);

extern "C" void func_0022A220(MARKER *pmarker)
{
    if (pmarker->cActivate == B_002DDF40.cplook.cActivate)
        return;
    pmarker->cActivate = B_002DDF40.cplook.cActivate;
    void *palo = pmarker->palo;
    QW posCam = B_002DDF40.mat.row[3];
    if (!palo)
        palo = pmarker;
    QW pos = PosLoWorld(palo);
    pmarker->fValid = 0;
    pmarker->dz = 0.0f;
    QW apos[4];
    PLANE aplane[4];
    QW plane;
    {
        VU_SCALE scale;
        scale.q = VectorFromWord(D_002C4490);
        apos[0] = pos;
        apos[1] = ScaleAddX(pos, g_2a2dc0, scale.q);
        apos[2] = ScaleAddX(posCam, g_2a2dc0, scale.q);
        apos[3] = posCam;
    }
    PLANE planeSight;
    BuildPlane(&planeSight, posCam, pos, apos[1]);
    plane = planeSight.plane;
    char frame[0x10];
    for (int i = 0; i < 4; i++) {
        QW edge = VectorSub(apos[(i + 1) % 4], apos[i]);
        VU_SCALE planeCopy;
        func_002564C0(&planeCopy);
        planeCopy.q = plane;
        QW normal = CrossProduct(edge, planeCopy.q);
        normal = ScaleByReciprocalX(normal, SqrtX(SquaredLength(normal)));
        InitPlaneFromNormalPos(&aplane[i], normal, apos[i]);
    }
    CStackFrame_Construct(frame);
    PLN **apln;
    {
        ALLOCREQ req;
        req.cb = 0x10000;
        req.cbAlign = 0x10;
        apln = (PLN **)PvAllocStackImpl__Fi(&req);
    }
    int cgeom;
    GEOM **ageom;
    {
        VU_SCALE scale;
        scale.q = VectorFromWord(D_002C4490);
        bevy_camera_follow_push_out(&B_003DD490, VectorMiniXyz(posCam, pos),
                                    ScaleAddX(VectorMaxXyz(posCam, pos), g_2a2dc0, scale.q), (void *)func_0014F030, 0, &cgeom,
                                    &ageom);
    }
    QW delta = VectorSub(pos, posCam);
    float length = LaneXMoved(SqrtX(SquaredLengthXy(delta)));
    float slopeMax = LaneZInGeneralRegister(delta) / length;
    float slopeBase = slopeMax;
    for (int igeom = 0; igeom < cgeom; igeom++) {
        GEOM *pgeom = ageom[igeom];
        BSPC *pbspc = (BSPC *)pgeom->field_0x68;
        s32 cplnLeft = 0x4000;
        PLN **pplnEnd = apln;
        switch (bevy_physics_point_118d08(pbspc->absp, pbspc->absp + pbspc->cbsp, 4, apos, &cplnLeft, &pplnEnd)) {
        case 1:
            continue;
        case 0:
            CStackFrame_Destructor(frame, 2);
            return;
        case 2:
            break;
        }
        int cpln = pplnEnd - apln;
        for (int ipln = 0; ipln < cpln; ipln++) {
            for (EDGE *pedge = apln[ipln]->pedge; pedge; pedge = pedge->pedgeNext) {
                if (!(((POLY *)pgeom->field_0x90)->apln[pedge->iplnOther].grf & 0x4000))
                    continue;
                QW posA = ((POLY *)pgeom->field_0x90)->apos[pedge->ipos0];
                QW posB = ((POLY *)pgeom->field_0x90)->apos[pedge->ipos1];
                float distanceA = LaneXMoved(PlaneDistance(plane, posA));
                float distanceB = LaneXMoved(PlaneDistance(plane, posB));
                if (0.0f < distanceA && 0.0f < distanceB)
                    continue;
                if (distanceA < 0.0f && distanceB < 0.0f)
                    continue;
                float t = distanceA / (distanceA - distanceB);
                VU_SCALE scale;
                scale.q = VectorFromFloat(1.0f - t);
                QW scaleA = scale.q;
                scale.q = VectorFromFloat(t);
                QW posHit = BlendX(scaleA, posA, scale.q, posB);
                int fInside = 0;
                if (LaneXMoved(PlaneDistance(aplane[0].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[1].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[2].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[3].plane, posHit)) < 0.0f)
                    fInside = 1;
                if (fInside) {
                    QW deltaHit = VectorSub(posHit, posCam);
                    float lengthHit = LaneXMoved(SqrtX(SquaredLengthXy(deltaHit)));
                    float slope = LaneZInGeneralRegister(deltaHit) / lengthHit;
                    if (slopeMax < slope)
                        slopeMax = slope;
                }
            }
        }
        for (int ipln = 0; ipln < cpln; ipln++)
            apln[ipln]->grf &= ~0x4000;
    }
    pmarker->fValid = 1;
    pmarker->dz = (slopeMax - slopeBase) * LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(posCam, pos))));
    CStackFrame_Destructor(frame, 2);
}
