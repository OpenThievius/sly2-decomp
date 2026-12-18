// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct SMP { char pad[0x10]; };
struct VT { char pad[0x108]; short delta; short index; QW (*fn)(void *); };
struct OBJ { char pad[0xC]; VT *vptr; char pad2[0xE8 - 0x10]; char *pextra; };
struct SOB { char pad[0x1BC]; int fActive; float sLimit; float gGain; };
struct JT { OBJ *pobj; char pad[4]; int state; char pad2[8]; SOB *pso; char pad3[4]; float u; };
struct Locals { QW up; QW curve; QW scaled; QW scratch; float sMax; float sMin; };
extern "C" {
void EvaluateCrvFromU(void *, int, QW *, float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void AddSoAcceleration(void *, QW);
extern SMP D_002BF700;
extern float g_2dded0[];
}
extern "C" void PresetJtAccelHide__FP2JT(JT *pjt)
{
    if (pjt->state == 3) {
        SOB *pso = pjt->pso;
        if (pso->fActive != 0) {
            Locals l;
            l.up = pjt->pobj->vptr->fn((char *)pjt->pobj + pjt->pobj->vptr->delta);
            EvaluateCrvFromU(pso, 0, &l.curve, pjt->u);
            QW dotSide = DotProduct(l.curve, *(QW *)(pjt->pobj->pextra + 0x80));
            QW dotUp = DotProduct(l.curve, l.up);
            float dotU = LaneX(dotUp);
            float dotS = LaneX(dotSide);
            GSmooth__FfffP3SMPPf(dotU, pso->sLimit, g_2dded0[1], &D_002BF700, &l.sMax);
            GSmooth__FfffP3SMPPf(dotU, -pso->sLimit, g_2dded0[1], &D_002BF700, &l.sMin);
            float sMin = l.sMin;
            float sMax = l.sMax;
            float target = pso->gGain * dotS;
            if (target < sMin)
                target = sMin;
            else if (sMax < target)
                target = sMax;
            float delta = target - dotS;
            l.scratch = VectorFromFloat(delta);
            l.scaled = VectorScaleX(l.curve, l.scratch);
            QW accel = l.scaled;
            AddSoAcceleration(pjt->pobj, accel);
        }
    }
}
