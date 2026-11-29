// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "sw.h"
#include "geom.h"
#include "xp.h"
struct FaceEmb { QW plane; int pad[2]; int flags; };
struct NodeEmb { int pad0[4]; QW pos; int pad1[0xC]; FaceEmb *pface; unsigned short *pindex; int base; NodeEmb *pnext; };
struct BlockEmb { int pad; QW *pvertices; };
struct GeomEmb { char pad[0x94]; QW *pvertices; };
extern "C" {
void func_002564C0(QW *);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, float, int, void *, void *, XP **);
}
extern "C" void MarkSoEmbeddedContacts(SW *psw, GEOM *pgeomA, GEOM *pgeomB, int count, int *aivertex, NodeEmb **apnode, XP **ppxpFirst)
{
    float other;
    NodeEmb *pnode;
    NodeEmb *pother;
    for (int index = 0; index < count; index++)
    {
        BlockEmb *pblock = (BlockEmb *)((char *)pgeomA + 0x90);
        QW *pvertices = pblock->pvertices;
        int ivertex = aivertex[index];
        NodeEmb *phead = apnode[index];
        float bestMinimum = -3.4028235e38f;
        float bestDistance;
        FaceEmb *pfaceBest = 0;
        QW normalBest;
        QW vertex = pvertices[ivertex];
        for (pnode = phead; pnode != 0; pnode = pnode->pnext)
        {
            FaceEmb *pface = pnode->pface;
            QW plane = pface->plane;
            if (!(pface->flags & 8))
            {
                pface->flags |= 8;
                float distance = LaneXMoved(PlaneDistance(plane, vertex));
                float minimum = distance;
                for (pother = phead; pother != 0; pother = pother->pnext)
                {
                    unsigned short *pindex = pother->pindex + (1 - pother->base);
                    other = LaneXMoved(PlaneDistance(plane, pvertices[*pindex]));
                    if (other < minimum)
                        minimum = other;
                }
                if (bestMinimum < minimum)
                {
                    normalBest = plane;
                    pfaceBest = pface;
                    bestMinimum = minimum;
                    bestDistance = distance;
                }
            }
        }
        for (pnode = phead; pnode != 0; pnode = pnode->pnext)
            pnode->pface->flags &= ~8;
        QW copy;
        func_002564C0(&copy);
        copy = normalBest;
        PxpAdd(psw, pgeomA, pgeomB, vertex, normalBest, bestDistance, 1, &((GeomEmb *)pgeomA)->pvertices[ivertex], pfaceBest, ppxpFirst);
        for (pother = phead; pother != 0; pother = pother->pnext)
        {
            other = LaneXMoved(PlaneDistance(normalBest, pother->pos));
            if (other < bestDistance)
            {
                QW pos = pother->pos;
                QW copy2;
                func_002564C0(&copy2);
                copy2 = normalBest;
                PxpAdd(psw, pgeomA, pgeomB, pos, normalBest, other, 2, pother->pindex, pfaceBest, ppxpFirst);
            }
        }
    }
}
