// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "sw.h"
struct BspNodeFsl { QW plane; char pad[0]; BspNodeFsl *pfront; BspNodeFsl *pback; int regionFront; int regionBack; };
struct LightGlowFsl { QW pos; char pad[0]; float base; float scale; };
struct LightFsl { char pad[0x100]; LightGlowFsl glow; };
struct LightSetFsl { QW low; QW high; };
struct LightDistFsl { float distance; LightFsl *plight; };
extern "C" {
void *memset(void *, int, unsigned);
void FindSwLights(SW *psw, QW pos, int clight, LightDistFsl *aldist)
{
    unsigned set[8];
    memset(aldist, 0, clight * 8);
    *(LightSetFsl *)set = *(LightSetFsl *)psw->setLightsGlobal;
    BspNodeFsl *pnode = (BspNodeFsl *)psw->abspnode;
    if (pnode) {
        unsigned *pregion;
        do {
            float distance = LaneXMoved(PlaneDistance(pnode->plane, pos));
            if (distance < 0.0f) {
                BspNodeFsl *pnext = pnode->pfront;
                if (!pnext) { pregion = (unsigned *)((char *)psw->aregion + (pnode->regionFront << 5)); break; }
                pnode = pnext;
            } else {
                BspNodeFsl *pnext = pnode->pback;
                if (!pnext) { pregion = (unsigned *)((char *)psw->aregion + (pnode->regionBack << 5)); break; }
                pnode = pnext;
            }
        } while (pnode);
        for (unsigned iword = 0; iword < 8; iword++)
            set[iword] |= pregion[iword];
    }
    unsigned iword = 0;
    do {
        unsigned bits = set[iword];
        while (bits) {
            unsigned rest = bits & (bits - 1);
            unsigned low = bits & ~rest;
            int ilight = iword << 5;
            if (low & 0xAAAAAAAA) ilight += 1;
            if (low & 0xCCCCCCCC) ilight += 2;
            if (low & 0xF0F0F0F0) ilight += 4;
            if (low & 0xFF00FF00) ilight += 8;
            if (low & 0xFFFF0000) ilight += 16;
            LightFsl *plight = (LightFsl *)psw->aplight[ilight];
            LightGlowFsl *pglow = &plight->glow;
            float root = LaneX(SqrtX(SquaredLength(VectorSub(pos, pglow->pos))));
            float score = pglow->base + pglow->scale * root;
            int slot = clight;
            while (slot > 0) {
                if (score < aldist[slot - 1].distance) break;
                if (slot < clight) aldist[slot] = aldist[slot - 1];
                slot--;
            }
            if (slot < clight) { aldist[slot].plight = plight; aldist[slot].distance = score; }
            bits = rest;
        }
        iword++;
    } while (iword < 8);
}
}
