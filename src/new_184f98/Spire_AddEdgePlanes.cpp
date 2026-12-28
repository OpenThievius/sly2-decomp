// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "spire.h"
#include "clock.h"
#include "sly2.h"
#include "plane.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "smp.h"
#define FLT_MAX 3.4028235e38f

extern "C" {
void FindClosestPointOnSegment(QW pos, QW pos0, QW pos1, QW *pposClosest, float *pu, float *pdist);
float GSmooth__FfffP3SMPPf(float g, float gGoal, float dt, SMP *psmp, float *pgSmoothed);
void SetPlane(PLANE *plane, s128 normal, f32 distance);

/* Adds a plane for each open edge of the spire's triangles that one of the points is near. */
void Spire_AddEdgePlanes(SPIRE *pspire, PLANELIST *plist, int cpos, QW *aposCheck, SMP *psmp, float radius)
{
    MATRIX4 mat = *((LO *)pspire)->PmatWorld();
    VECTOR aposWorld[3];
    VECTOR posClosest;
    PLANE plane;
    float dist;
    float distSmoothed;
    QW planeBest;
    float svAverage = (psmp->svFast + psmp->svSlow) * 0.5f;
    float dt = g_2dded0.dt * 0.5f;
    float margin = psmp->dtFast * svAverage;
    for (int iface = 0; iface < pspire->ctri; iface++) {
        s32 *aipos = pspire->atri + iface * 3;
        if (pspire->aneighbor[iface * 3 + 0] == -1 || pspire->aneighbor[iface * 3 + 1] == -1 || pspire->aneighbor[iface * 3 + 2] == -1) {
            QW pos0World = TransformPoint(pspire->avert[aipos[0]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[0] = pos0World;
            QW pos1World = TransformPoint(pspire->avert[aipos[1]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[1] = pos1World;
            QW pos2World = TransformPoint(pspire->avert[aipos[2]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            *(QW *)&aposWorld[2] = pos2World;
            QW normal = CrossProduct(VectorSub(pos1World, pos0World), VectorSub(pos2World, pos0World));
            for (int iedge = 0; iedge < 3; iedge++) {
                if (pspire->aneighbor[iface * 3 + iedge] == -1) {
                    QW pos0 = *(QW *)&aposWorld[(iedge + 1) % 3];
                    QW pos1 = *(QW *)&aposWorld[(iedge + 2) % 3];
                    float distBest = FLT_MAX;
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
                    if (distBest != FLT_MAX) {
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
