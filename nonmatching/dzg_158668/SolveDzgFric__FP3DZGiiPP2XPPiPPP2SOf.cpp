// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dzg.h"
#include "phys.h"
#include "so.h"
#include "xp.h"
#include "clock.h"
struct VectorPair { QW best; QW vec; };
extern "C" {
void SolveDzg__FP3DZGiiPP2XPPiPPP2SO(DZG *, int);
void AppendDzgDz__FP3DZGP2DZ(DZG *, DZ *, DZCONTACT *);
extern float D_002BDDE8;
void SolveDzgFric__FP3DZGiiPP2XPPiPPP2SOf(DZG *dzg, int flags) {
    union VU_SCALE { QW q; VECTOR v; };
    VectorPair frame;
    for (;;) {
        SolveDzg__FP3DZGiiPP2XPPiPPP2SO(dzg, flags);
        float bestSquared = 0.01f;
        XP *bestObject = 0;
        int bestIndex = -1;
        VECTOR *bestZero = (VECTOR *)&frame.best;
        bestZero->z = 0.0f;
        bestZero->y = 0.0f;
        bestZero->x = 0.0f;
        for (int index = 0; index < dzg->cxp; index++) {
            if (dzg->adz[index].pother)
                continue;
            if (dzg->adz[index].sdv < 0.0001f)
                continue;
            XP *object = ((XP **)dzg->axp)[index];
            if (object->friction < 0.0001f)
                continue;
            frame.vec = object->velRel;
            DZ *entry = (DZ *)dzg->adz;
            for (int pair = 0; pair < dzg->cdz; pair++, entry++) {
                float weight = entry->sdv;
                if (weight != 0.0f) {
                    DZCONTACT *group = &((DZCONTACT *)dzg->axpd)[pair];
                    VU_SCALE scale;
                    scale.q = VectorFromFloat(weight);
                    frame.vec = ScaleAddX(frame.vec, group->adirection[index], scale.q);
                }
            }
            QW along = VectorScaleX(object->normal, DotProduct(frame.vec, object->normal));
            frame.vec = VectorSub(frame.vec, along);
            float squared = LaneX(SquaredLength(frame.vec));
            if (bestSquared < squared) {
                frame.best = frame.vec;
                bestSquared = squared;
                bestIndex = index;
                bestObject = object;
            }
        }
        if (!bestObject)
            return;
        DZ *chosen = &dzg->adz[bestIndex];
        DZ *fresh = &dzg->adz[dzg->cdz];
        DZCONTACT *group = &((DZCONTACT *)dzg->axpd)[dzg->cdz];
        fresh->pother = chosen;
        chosen->pother = fresh;
        float length = Sqrt(bestSquared);
        fresh->sf = -length;
        group->pxp = bestObject;
        frame.vec = VectorFromWord(*(u32 *)&fresh->sf);
        group->direction = ScaleByReciprocalX(frame.best, frame.vec);
        fresh->dzk = 1;
        float limit;
        if (bestObject->kind == 0xE) {
            PHYS *attached = bestObject->axpd[0].psoRoot->pphys;
            if (flags & 1) {
                float a = -attached->gravity[2] * attached->field_0xD0;
                float c = a * g_2dded0.dt;
                limit = bestObject->friction * (__builtin_fabsf(fresh->pother->sdv) > c ? __builtin_fabsf(fresh->pother->sdv) : c);
            } else {
                float c = attached->field_0xD0 * D_002BDDE8;
                float d = bestObject->friction * __builtin_fabsf(fresh->pother->sdv);
                limit = c < d ? c : d;
            }
        } else {
            limit = __builtin_fabsf(fresh->pother->sdv) * bestObject->friction;
        }
        fresh->hi = limit;
        fresh->lo = -fresh->hi;
        AppendDzgDz__FP3DZGP2DZ(dzg, fresh, group);
    }
}
}
