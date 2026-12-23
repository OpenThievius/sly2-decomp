// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "alloc.h"
#include "cm.h"
#include "geom.h"
#include "sw.h"
#include "vectorops.h"
union VU_SCALE { QW q; VECTOR v; };
union PLANE { QW plane; struct { float x, y, z, w; } parts; };
/* a face of a shape (geom.h's GEOMSURF) with the mark the BSP walk sets in its flags */
struct PLN { QW plane; GEOMEDGE *pedge; s32 reserved; s32 grf; s32 pad; };
struct BSP { BSP *pbspNeg; BSP *pbspPos; PLN *ppln; };
struct MARKER {
    u8 unknown_0x0[0x168];
    void *palo;
    u8 unknown_0x16C[0xC];
    s32 cActivate;
    s32 fValid;
    float dz;
};
struct VU_QUAD {
    QW m_q;
    VU_QUAD() __asm__("func_002564C0");
};
class CStackFrame {
public:
    void *m_pvStack;
    CStackFrame();
    ~CStackFrame();
};
extern "C" {
QW PosLoWorld(void *);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, GEOM ***);
s32 bevy_physics_point_118d08(BSP *, BSP *, s32, QW *, s32 *, PLN ***);
int func_0014F030(void *, void *);
extern SW B_003DD490;
extern QW g_2a2dc0;
extern float D_002C4490;
}
void BuildPlane(PLANE *, QW, QW, QW);
void InitPlaneFromNormalPos(PLANE *, QW, QW);

/* A position raised along the world up */
static inline QW Raised(QW position)
{
    return ScaleAddX(position, g_2a2dc0, VectorHolderFromValue(D_002C4490).m_q);
}

/* The plane through three points */
static inline QW PlaneThrough(QW posA, QW posB, QW posC)
{
    PLANE plane;
    BuildPlane(&plane, posA, posB, posC);
    return plane.plane;
}

/* The corners of the vertical sight quad: the point and the camera, and the same two raised by the scale of D_002C4490 */
static inline void SetSightQuad(QW *apos, const QW &posCam, const QW &pos)
{
    apos[0] = pos;
    apos[1] = Raised(pos);
    apos[2] = Raised(posCam);
    apos[3] = posCam;
}

/* The point at the fraction t from posA to posB */
static inline QW PosBlend(const QW &posA, const QW &posB, float t)
{
    VU_SCALE scale;
    scale.q = VectorFromFloat(1.0f - t);
    QW scaleA = scale.q;
    scale.q = VectorFromFloat(t);
    return BlendX(scaleA, posA, scale.q, posB);
}

/* The world position of the object the marker is on, or of the marker itself */
static inline QW PosMarker(MARKER *pmarker)
{
    if (pmarker->palo)
        return PosLoWorld(pmarker->palo);
    return PosLoWorld(pmarker);
}

extern "C" void func_0022A220(MARKER *pmarker)
{
    if (pmarker->cActivate == B_002DDF40.cplook.cActivate)
        return;
    pmarker->cActivate = B_002DDF40.cplook.cActivate;
    VectorHolder posCam = HolderOf(B_002DDF40.mat.row[3]);
    VectorHolder pos = HolderOf(PosMarker(pmarker));
    pmarker->fValid = 0;
    pmarker->dz = 0.0f;
    QW apos[4];
    PLANE aplane[4];
    SetSightQuad(apos, posCam.m_q, pos.m_q);
    QW plane = PlaneThrough(posCam.m_q, pos.m_q, apos[1]);
    for (int i = 0; i < 4; i++) {
        QW edge = VectorSub(*(apos + (i + 1) % 4), *(apos + i));
        VU_QUAD planeCopy;
        planeCopy.m_q = plane;
        QW normal = CrossProduct(edge, planeCopy.m_q);
        normal = ScaleByReciprocalX(normal, SqrtX(SquaredLength(normal)));
        InitPlaneFromNormalPos(&aplane[i], normal, *(apos + i));
    }
    CStackFrame frame;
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
        bevy_camera_follow_push_out(&B_003DD490, VectorMiniXyz(posCam.m_q, pos.m_q),
                                    ScaleAddX(VectorMaxXyz(posCam.m_q, pos.m_q), g_2a2dc0, VectorHolderFromMemory(D_002C4490).m_q), (void *)func_0014F030, 0, &cgeom,
                                    &ageom);
    }
    QW delta = VectorSub(pos.m_q, posCam.m_q);
    float length = LaneXMoved(SqrtX(SquaredLengthXy(delta)));
    float slopeMax = LaneZInGeneralRegister(delta) / length;
    float slopeBase = slopeMax;
    for (int igeom = 0; igeom < cgeom; igeom++) {
        GEOM *pgeom = ageom[igeom];
        GEOMBSP *pbspc = &pgeom->bsp;
        s32 cplnLeft = 0x4000;
        PLN **pplnEnd = apln;
        switch (bevy_physics_point_118d08(pbspc->absp, pbspc->absp + pbspc->cbspBound, 4, apos, &cplnLeft, &pplnEnd)) {
        case 1:
            continue;
        case 0:
            return;
        case 2:
            break;
        }
        int cpln = pplnEnd - apln;
        int ipln;
        for (ipln = 0; ipln < cpln; ipln++) {
            for (GEOMEDGE *pedge = apln[ipln]->pedge; pedge; pedge = pedge->apedgeNext[0]) {
                PLN *pplnOther = (PLN *)pgeom->shapeWorld.asurf + pedge->aisurf[1];
                if (!(pplnOther->grf & 0x4000))
                    continue;
                VectorHolder posStart = HolderOf(pgeom->shapeWorld.apos[pedge->aipos[0]]);
                VectorHolder posEnd = HolderOf(pgeom->shapeWorld.apos[pedge->aipos[1]]);
                float distanceA = LaneXMoved(PlaneDistance(plane, posStart.m_q));
                float distanceB = LaneXMoved(PlaneDistance(plane, posEnd.m_q));
                if (0.0f < distanceA && 0.0f < distanceB)
                    continue;
                if (distanceA < 0.0f && distanceB < 0.0f)
                    continue;
                float t = distanceA / (distanceA - distanceB);
                QW posHit = PosBlend(posStart.m_q, posEnd.m_q, t);
                int fInside = 0;
                if (LaneXMoved(PlaneDistance(aplane[0].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[1].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[2].plane, posHit)) < 0.0f &&
                    LaneXMoved(PlaneDistance(aplane[3].plane, posHit)) < 0.0f)
                    fInside = 1;
                if (fInside) {
                    delta = VectorSub(posHit, posCam.m_q);
                    float lengthHit = LaneXMoved(SqrtX(SquaredLengthXy(delta)));
                    float slope = LaneZInGeneralRegister(delta) / lengthHit;
                    if (slopeMax < slope)
                        slopeMax = slope;
                }
            }
        }
        for (ipln = 0; ipln < cpln; ipln++)
            apln[ipln]->grf &= ~0x4000;
    }
    pmarker->fValid = 1;
    pmarker->dz = (slopeMax - slopeBase) * LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(posCam.m_q, pos.m_q))));
}
