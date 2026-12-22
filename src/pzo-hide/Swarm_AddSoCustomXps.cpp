// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "sw.h"
#include "geom.h"
#include "xp.h"
#include "lsg.h"
#include "pzo_hide.h"
struct RIDERV { union { QW pos; float aPos[4]; }; u8 unknown_0x10[0x50]; RIDERV *pridersNext; };
/* the words of a shape's two blocks (GEOM::field_0x78, field_0x90) that this function reads */
struct HULLPOINTS { u8 unknown_0x0[4]; QW *apos; };
struct HULLPLANES { s32 cpos; QW *anormal; };
union VUQ { QW q; VECTOR v; float g[4]; };
extern "C" {
extern SW B_003DD490;
extern VECTOR g_2a2da0;
void func_001F5990(SWARM *swarm, GEOM *other, int a2, void *a3, void *a4, XP **ppxpFirst);
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, LSG *);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, int, void *, int, float, XP **);
void Swarm_AddSoCustomXps(SWARM *swarm, GEOM *other, int a2, void *a3, void *a4, XP **ppxpFirst)
{
    func_001F5990(swarm, other, a2, a3, a4, ppxpFirst);
    if (!(other->grf & (1UL << 49)))
        return;
    QW center = other->pxf->matWorld.row[3];
    for (int igroup = 0; igroup < swarm->cgroup; igroup++)
    {
        SWARMGROUP *pgroup = &swarm->agroup[igroup];
        float radius = other->radius + pgroup->gap;
        for (RIDERV *prider = (RIDERV *)pgroup->dl.head; prider != 0; prider = prider->pridersNext)
        {
            VUQ dir, edgeA, edgeB;
            dir.q = VectorSub(prider->pos, center);
            dir.g[2] = 0.0f;
            QW deltaMoved = VectorFromQuad(dir.q);
            QW len = SqrtX(DotProduct(deltaMoved, deltaMoved));
            if (LaneXMoved(len) < 0.0001f)
                dir.v = g_2a2da0;
            else
                dir.q = ScaleByReciprocalX(deltaMoved, len);
            float distance = LaneXMoved(len);
            if (distance < radius)
            {
                QW normal = dir.q;
                edgeA.q = VectorFromFloat(-other->radius);
                QW point = ScaleAddX(center, normal, edgeA.q);
                PxpAdd(&B_003DD490, &swarm->ageom[swarm->cgeom - 1], other, point, normal, 10, prider, 0, distance - radius, ppxpFirst);
            }
            else
            {
                for (int ipos = other->cfixed; ipos < ((HULLPLANES *)other->field_0x90)->cpos; ipos++)
                {
                    LSG alsg[2];
                    MATRIX4 *pmat = &other->matWorld;
                    VUQ scale;
                    QW row1 = pmat->row[1];
                    QW row2 = pmat->row[2];
                    QW point = ((HULLPOINTS *)other->field_0x78)->apos[ipos];
                    QW row3 = pmat->row[3];
                    QW row0 = pmat->row[0];
                    edgeA.q = TransformPoint(point, row0, row1, row2, row3);
                    edgeB.q = ((HULLPLANES *)other->field_0x90)->anormal[ipos];
                    float height = prider->aPos[2];
                    edgeB.g[2] = height;
                    edgeA.g[2] = height;
                    if (ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(prider->pos, radius, edgeA.q, edgeB.q, 2, alsg) > 0)
                    {
                        QW normal = alsg[0].anormal[0];
                        scale.q = VectorFromWord(*(u32 *)&other->radius);
                        QW contact = ScaleAddX(edgeB.q, normal, scale.q);
                        float planeDistance = LaneXMoved(PlaneDistance(normal, edgeB.q));
                        PxpAdd(&B_003DD490, &swarm->ageom[swarm->cgeom - 1], other, contact, normal, 10, prider, 0, planeDistance - other->radius, ppxpFirst);
                        break;
                    }
                }
            }
        }
    }
}
}
