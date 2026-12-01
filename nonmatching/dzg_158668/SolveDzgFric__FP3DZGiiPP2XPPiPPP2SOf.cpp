// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dzg.h"
struct Dz158B20;
struct Row158B20 { QW row; };
struct Attached158B20 { char pad0[0x88]; float a88; char pad8C[0x44]; float aD0; };
struct Obj158B20 {
    char pad0[8];
    char *parent;
    char pad0C[0x74];
    QW axis;
    char pad90[4];
    float mass;
    char pad98[4];
    int kind;
    char padA0[0x10];
    QW velocity;
};
struct Dz158B20 {
    int kind;
    float negScale;
    float scaleLimit;
    float weight;
    float unk10;
    char pad14[8];
    Dz158B20 *link;
    char pad20[8];
};
struct Group158B20 {
    char pad0[0x40];
    QW direction;
    Obj158B20 *object;
    Row158B20 *rows;
    char pad58[8];
};
struct Zero158B20 { float x, y, z; };
struct Frame158B20 { QW best; QW vec; };
extern "C" {
void SolveDzg__FP3DZGiiPP2XPPiPPP2SO(DZG *, int);
void AppendDzgDz__FP3DZGP2DZ(DZG *, Dz158B20 *);
extern float g_2dded0[];
void SolveDzgFric__FP3DZGiiPP2XPPiPPP2SOf(DZG *dzg, int flags) {
    union VU_SCALE { QW q; VECTOR v; };
    Frame158B20 frame;
    for (;;) {
        SolveDzg__FP3DZGiiPP2XPPiPPP2SO(dzg, flags);
        float bestSquared = 0.01f;
        Obj158B20 *bestObject = 0;
        int bestIndex = -1;
        Zero158B20 *bestZero = (Zero158B20 *)&frame.best;
        bestZero->z = 0.0f;
        bestZero->y = 0.0f;
        bestZero->x = 0.0f;
        for (int index = 0; index < dzg->cxp; index++) {
            if (((Dz158B20 *)dzg->adz)[index].link)
                continue;
            if (((Dz158B20 *)dzg->adz)[index].weight < 0.0001f)
                continue;
            Obj158B20 *object = ((Obj158B20 **)dzg->axp)[index];
            if (object->mass < 0.0001f)
                continue;
            frame.vec = object->velocity;
            Dz158B20 *entry = (Dz158B20 *)dzg->adz;
            for (int pair = 0; pair < dzg->cdz; pair++, entry++) {
                float weight = entry->weight;
                if (weight != 0.0f) {
                    Group158B20 *group = &((Group158B20 *)dzg->axpd)[pair];
                    VU_SCALE scale;
                    scale.q = VectorFromFloat(weight);
                    frame.vec = ScaleAddX(frame.vec, group->rows[index].row, scale.q);
                }
            }
            QW axis = object->axis;
            QW along = VectorScaleX(axis, DotProduct(frame.vec, axis));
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
        Dz158B20 *chosen = &((Dz158B20 *)dzg->adz)[bestIndex];
        Dz158B20 *fresh = &((Dz158B20 *)dzg->adz)[dzg->cdz];
        Group158B20 *group = &((Group158B20 *)dzg->axpd)[dzg->cdz];
        fresh->link = chosen;
        chosen->link = fresh;
        float length = Sqrt(bestSquared);
        fresh->unk10 = -length;
        group->object = bestObject;
        frame.vec = VectorFromWord(*(u32 *)&fresh->unk10);
        group->direction = ScaleByReciprocalX(frame.best, frame.vec);
        fresh->kind = 1;
        float limit;
        if (bestObject->kind == 0xE) {
            char *parent = bestObject->parent;
            Attached158B20 *attached = *(Attached158B20 **)(parent + 0xE8);
            if (flags & 1) {
                float a = -attached->a88 * attached->aD0;
                float c = a * g_2dded0[1];
                limit = bestObject->mass * (__builtin_fabsf(fresh->link->weight) > c ? __builtin_fabsf(fresh->link->weight) : c);
            } else {
                float c = attached->aD0 * 1500.0f;
                float d = bestObject->mass * __builtin_fabsf(fresh->link->weight);
                limit = c < d ? c : d;
            }
        } else {
            limit = __builtin_fabsf(fresh->link->weight) * bestObject->mass;
        }
        fresh->scaleLimit = limit;
        fresh->negScale = -fresh->scaleLimit;
        AppendDzgDz__FP3DZGP2DZ(dzg, fresh);
    }
}
}
