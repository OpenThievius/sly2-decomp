// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "geom.h"
#include "xf.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "stackframe.h"
#include "sbi.h"
#include "vectorquad.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FFilterDprizeObjects(void *, GEOM *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, GEOM *), void *, int *, GEOM ***);
struct BSP;
int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW posCenter, float radius, GEOM *pgeom, int cbspMax, int cbspPruned, BSP *abspPruned, int csbiMax, SBI *asbi);
float SplitVectorAlongAxis(QW, QW, QW *, QW *);
extern SW B_003DD490;
extern QW RO_002A2DE0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float D_002C0D74;
extern float D_002C0D78;
}

/* *presult = the unit vector of `v`, or the fallback when it is shorter than 0.0001 */
static inline float NormalizeOrFallback(QW *presult, QW v, const QW &fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneXMoved(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(v, length);
    return LaneXMoved(length);
}

#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: clang has no <? */
#endif

/* Bounces a dropped prize off what it has sunk into. Of the shapes found about it, the deepest one it moves towards gives the normal and
   the depth: a sphere by its centre, another by its BSP. A falling prize on a floor keeps part of its speed up and across, each capped, and
   the first time its speed along the normal is low it hops with a fixed rise; otherwise it keeps part of its speed along the normal and
   across it. Then it is pushed out */
extern "C" void CheckDprizeBounce(DPRIZE *pdprize)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    float dDepth = 0.0f;
    QW posLow = ScaleAddX(PosLoWorld(pdprize), RO_002A2DE0, VectorHolderFromFloat(-pdprize->field_0x1D8).m_q);
    QW posHigh = ScaleAddX(PosLoWorld(pdprize), RO_002A2DE0, VectorHolderFromMemory(pdprize->field_0x1D8).m_q);
    VECTORQUAD direction;
    VECTORQUAD normal;
    SBI asbi[8];
    VECTORQUAD velocity;
    int cgeom;
    GEOM **apgeom;
    bevy_camera_follow_push_out(&B_003DD490, posLow, posHigh, FFilterDprizeObjects, 0, &cgeom, &apgeom);
    for (int igeom = 0; igeom < cgeom; igeom++) {
        GEOM *pgeom = apgeom[igeom];
        if (pgeom->grf & GEOM_SPHERE) {
            QW posGeom = pgeom->pxf->matWorld.row[3];
            QW offset = VectorSub(posGeom, PosLoWorld(pdprize));
            float depth = LaneXMoved(SqrtX(SquaredLength(offset))) - pgeom->radius - pdprize->field_0x1D8;
            if (depth < dDepth) {
                QW fallback = g_2a2da0;
                QW unit;
                NormalizeOrFallback(&unit, VectorSub(pdprize->posSpawn, pgeom->pxf->matWorld.row[3]), fallback);
                direction.q = unit;
                if (LaneXMoved(DotProductSharingOnes(*(QW *)&pdprize->velocity, direction.q)) < 0.0f) {
                    dDepth = depth;
                    normal.q = direction.q;
                }
            }
        } else if (pgeom->bsp.absp != 0) {
            int csbi = CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(PosLoWorld(pdprize), pdprize->field_0x1D8, pgeom, 0x7FFFFFFF, 0, 0, 8, asbi);
            for (int isbi = 0; isbi < csbi; isbi++) {
                SBI *psbi = &asbi[isbi];
                float depth = LaneXMoved(DotProductSharingOnes(psbi->pos, psbi->normal)) - ((VECTOR *)&psbi->normal)->w;
                if (depth < dDepth && LaneXMoved(DotProductSharingOnes(*(QW *)&pdprize->velocity, psbi->normal)) < 0.0f) {
                    normal.q = psbi->normal;
                    dDepth = depth;
                }
            }
        }
    }
    if (dDepth < 0.0f) {
        if (normal.v.z > 0.7f && pdprize->dprizes == DPRIZES_FALLING) {
            VECTORQUAD across;
            float sUp = SplitVectorAlongAxis(*(QW *)&pdprize->velocity, g_2a2dc0, 0, &across.q);
            float sAcross = NormalizeHolder(HolderOf(across.q), &across.q, g_2a2dd0);
            float svAcross = GMin(pdprize->field_0x1E4 * sAcross, D_002C0D74);
            sUp = GMin(-pdprize->field_0x1E0 * sUp, D_002C0D78);
            velocity.q = BlendX(VectorHolderFromFloat(svAcross).m_q, across.q, VectorHolderFromFloat(sUp).m_q, g_2a2dc0);
            if (pdprize->landing == 0) {
                int fSlow = LaneXMoved(DotProductSharingOnes(velocity.q, normal.q)) < pdprize->field_0x1D0;
                if (fSlow) {
                    velocity.q = BlendX(VectorHolderFromFloat(svAcross).m_q, across.q, VectorHolderFromMemory(pdprize->field_0x1D4).m_q, g_2a2dc0);
                    pdprize->landing = 1;
                }
            }
        } else {
            VECTORQUAD along;
            VECTORQUAD across;
            SplitVectorAlongAxis(*(QW *)&pdprize->velocity, normal.q, &along.q, &across.q);
            velocity.q = BlendX(VectorHolderFromFloat(-pdprize->field_0x1E0).m_q, along.q, VectorHolderFromMemory(pdprize->field_0x1E4).m_q, across.q);
        }
        pdprize->posSpawn = ScaleAddX(pdprize->posSpawn, normal.q, VectorHolderFromFloat(-dDepth).m_q);
        *(QW *)&pdprize->velocity = velocity.q;
    }
    CStackFrame_Destructor(&frame, 2);
}
