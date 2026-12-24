// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "geom.h"
#include "xf.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"

/* a crossing of a sphere with a BSP: the point and the plane (as in sw/FreeSwMqList_file.cpp) */
union PLANE { QW q; VECTOR v; };
struct SBI { QW pos; PLANE normal; int xpk; int cookie; };

extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
QW PosLoWorld(void *);
int FFilterDprizeObjects(void *, GEOM *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, GEOM *), void *, int *, GEOM ***);
int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW, float, GEOM *, int, int, void *, int, SBI *);
float SProjectVector__FP6VECTORT0(QW, QW, QW *, QW *);
extern SW B_003DD490;
extern QW RO_002A2DE0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float D_002C0D74;
extern float D_002C0D78;
}

/* *presult = the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline float NormalizeOrFallback(QW *presult, QW vector, const QW &fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: clang has no <? */
#endif

/* Bounces a dropped prize off what it has sunk into. Of the solids that a vertical segment of its size meets, the deepest one it moves
   towards gives the normal and the depth: a round one by its centre, another by its BSP. On a floor (state 4) it hops along the ground
   with a fixed rise the first time it lands, elsewhere it keeps part of its speed along the normal and across it. Then it is pushed out */
extern "C" void CheckDprizeBounce(DPRIZE *pdprize)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    float dDepth = 0.0f;
    QW posLow = ScaleAddX(PosLoWorld(pdprize), RO_002A2DE0, VectorHolderFromFloat(-pdprize->field_0x1D8).m_q);
    QW posHigh = ScaleAddX(PosLoWorld(pdprize), RO_002A2DE0, VectorHolderFromMemory(pdprize->field_0x1D8).m_q);
    PLANE direction;
    PLANE normal;
    SBI asbi[8];
    PLANE velocity;
    int cgeom;
    GEOM **apgeom;
    bevy_camera_follow_push_out(&B_003DD490, posLow, posHigh, FFilterDprizeObjects, 0, &cgeom, &apgeom);
    for (int igeom = 0; igeom < cgeom; igeom++) {
        GEOM *pgeom = apgeom[igeom];
        if (pgeom->grf & (1ULL << 49)) {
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
        } else if (*(void **)&pgeom->field_0x68[0xC] != 0) {
            int csbi = CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(PosLoWorld(pdprize), pdprize->field_0x1D8, pgeom, 0x7FFFFFFF, 0, 0, 8, asbi);
            for (int isbi = 0; isbi < csbi; isbi++) {
                SBI *psbi = &asbi[isbi];
                float depth = LaneXMoved(DotProductSharingOnes(psbi->pos, psbi->normal.q)) - psbi->normal.v.w;
                if (depth < dDepth && LaneXMoved(DotProductSharingOnes(*(QW *)&pdprize->velocity, psbi->normal.q)) < 0.0f) {
                    normal.q = psbi->normal.q;
                    dDepth = depth;
                }
            }
        }
    }
    if (dDepth < 0.0f) {
        if (0.7f < normal.v.z && pdprize->dprizes == 4) {
            PLANE across;
            float sUp = SProjectVector__FP6VECTORT0(*(QW *)&pdprize->velocity, g_2a2dc0, 0, &across.q);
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
            PLANE along;
            PLANE across;
            SProjectVector__FP6VECTORT0(*(QW *)&pdprize->velocity, normal.q, &along.q, &across.q);
            velocity.q = BlendX(VectorHolderFromFloat(-pdprize->field_0x1E0).m_q, along.q, VectorHolderFromMemory(pdprize->field_0x1E4).m_q, across.q);
        }
        pdprize->posSpawn = ScaleAddX(pdprize->posSpawn, normal.q, VectorHolderFromFloat(-dDepth).m_q);
        *(QW *)&pdprize->velocity = velocity.q;
    }
    CStackFrame_Destructor(frame, 2);
}
