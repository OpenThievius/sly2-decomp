// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "step.h"
#include "ps2inline.h"

struct CollisionGeometry { u8 unknown_0x0[0x94]; QW *aposWorld; u32 field98; char *aface; };
struct CollisionEdge { unsigned short a, b; char faceByte[4]; CollisionEdge *next0; CollisionEdge *next1; };
struct CollisionFace { u32 field0, field4; float nz; int unk; CollisionEdge *list0; CollisionEdge *list1; };
extern "C" void ClosestPointOnSegment(QW pos, QW posA, QW posB, QW *pclosest, float *pu, float *pdist);
extern "C" long bevy_physics_motor_2048c8(STEP *pstep, QW pos, CollisionGeometry *pgeom, CollisionFace *pfaceStart)
{
    CollisionFace *visited[32];
    VECTOR closest;
    float distance;
    float reach = pstep->zHullLowest - pstep->vecLocal.z;
    float reachScaled = reach * 1.45f;
    float walkable = 0.7f;
    int count = 1;
    visited[0] = pfaceStart;
    for (int ivisited = 0; ivisited < count; ivisited++) {
        CollisionFace *pface = visited[ivisited];
        for (int ilist = 0; ilist < 2; ilist++) {
            CollisionEdge *pedge = ilist == 0 ? pface->list0 : pface->list1;
            float posz = LaneZ(pos);
            while (pedge) {
                ClosestPointOnSegment(pos, pgeom->aposWorld[pedge->a], pgeom->aposWorld[pedge->b], (QW *)&closest, 0, &distance);
                if (reachScaled < distance || posz + reach < closest.z) {
                } else {
                    CollisionFace *pneighbor = (CollisionFace *)(pgeom->aface + *(unsigned short *)&pedge->faceByte[2 - ilist * 2] * 0x20);
                    if (walkable < pneighbor->nz)
                        return 1;
                    for (int k = 0;; k++) {
                        if (k >= count) {
                            if ((unsigned)count < 0x20)
                                visited[count++] = pneighbor;
                            break;
                        }
                        if (visited[k] == pneighbor)
                            break;
                    }
                }
                pedge = ilist == 0 ? pedge->next0 : pedge->next1;
            }
        }
    }
    return 0;
}
