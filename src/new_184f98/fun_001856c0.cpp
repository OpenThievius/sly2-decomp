// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "clock.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
/* a plane: its unit normal in xyz, its distance along it in w (SetPlane writes the normal, then w) */
union PLANE {
    QW normal;
    VECTOR parts;
};
/* the planes the caller collects: func_001856B8 clears the count */
struct PLANELIST {
    s32 cplane;
    u8 unknown_0x4[0xC];
    VECTOR aplane[1];
};
/* a smoothing block as this function reads it (GSmooth's SMP) */
struct SMP {
    f32 svFast;
    f32 svSlow;
    f32 dtFast;
};
/* an object with a triangle mesh: positions, and per face three position indices and the faces across its three edges (-1 for none) */
struct FACESHAPE : LO {
    u8 unknown_0x50[0x94];
    QW *apos;
    s32 cface;
    s32 (*aiposFace)[3];
    s32 *aifaceAdjacent;
};
extern "C" {
void FindClosestPointOnSegment(QW pos, QW pos0, QW pos1, QW *pposClosest, float *pu, float *pdist);
float GSmooth__FfffP3SMPPf(float g, float gGoal, float dt, SMP *psmp, float *pgSmoothed);
void SetPlane(PLANE *pplane, QW normal, float distance);

void func_001856C0(FACESHAPE *pshape, PLANELIST *plist, int cpos, QW *aposCheck, SMP *psmp, float radius)
{
    MATRIX4 mat = *pshape->PmatWorld();
    VECTOR aposWorld[3];
    VECTOR posClosest;
    PLANE plane;
    float dist;
    float distSmoothed;
    QW planeBest;
    float svAverage = (psmp->svFast + psmp->svSlow) * 0.5f;
    float dt = g_2dded0.dt * 0.5f;
    float margin = psmp->dtFast * svAverage;
    for (int iface = 0; iface < pshape->cface; iface++) {
        s32 *aipos = pshape->aiposFace[iface];
        if (pshape->aifaceAdjacent[iface * 3 + 0] == -1 || pshape->aifaceAdjacent[iface * 3 + 1] == -1 || pshape->aifaceAdjacent[iface * 3 + 2] == -1) {
            QW pos0World = TransformPoint(pshape->apos[aipos[0]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[0] = pos0World;
            QW pos1World = TransformPoint(pshape->apos[aipos[1]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[1] = pos1World;
            QW pos2World = TransformPoint(pshape->apos[aipos[2]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[2] = pos2World;
            QW normal = CrossProduct(VectorSub(pos1World, pos0World), VectorSub(pos2World, pos0World));
            for (int iedge = 0; iedge < 3; iedge++) {
                if (pshape->aifaceAdjacent[iface * 3 + iedge] == -1) {
                    QW pos0 = *(QW *)&aposWorld[(iedge + 1) % 3];
                    QW pos1 = *(QW *)&aposWorld[(iedge + 2) % 3];
                    float distBest = 3.4028235e38f;
                    for (int ipos = 0; ipos < cpos; ipos++) {
                        QW normalEdge = CrossProduct(normal, VectorSub(pos1, pos0));
                        QW pos = aposCheck[ipos];
                        FindClosestPointOnSegment(pos, pos0, pos1, (QW *)&posClosest, 0, &dist);
                        if (dist < radius + margin) {
                            QW normalUnit = ScaleByReciprocalX(normalEdge, SqrtX(DotProduct(normalEdge, normalEdge)));
                            float distPlane = LaneX(DotProduct(normalUnit, VectorSub(pos, *(QW *)&posClosest)));
                            GSmooth__FfffP3SMPPf(radius, distPlane, dt, psmp, &distSmoothed);
                            if (distSmoothed < distBest) {
                                distBest = distSmoothed;
                                SetPlane(&plane, normalUnit, distBest);
                                planeBest = plane.normal;
                            }
                        }
                    }
                    if (distBest != 3.4028235e38f) {
                        int iplane = plist->cplane;
                        plist->cplane = iplane + 1;
                        *(QW *)&plist->aplane[iplane] = planeBest;
                    }
                }
            }
        }
    }
}
}
