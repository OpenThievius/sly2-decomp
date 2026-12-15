/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "dysh.h"
#include "stepguard.h"
#include "swfind.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern SW B_003DD490;
extern u32 D_002C43F0;
extern float D_002C43F4;
extern QW D_002A2DE0;
void RemoveSoXa__FP2SOP2XA(SO *, XA *);
void AddSoXa__FP2SOP2XA(SO *, XA *);
STEPGUARD *func_00205458(STEPGUARD *, int);
void func_0017A8C8(void *, int);
void func_0012D108(void *, QW);
void SetGadgetObjState(GADGETOBJ *, int);
QW PosLoWorld(LO *);
int FCanSetGuardMode(STEPGUARD *, int);
void PostGuardStunCommand(void *, void *);
}
extern "C" void SetDyshState(DYSH *self, int state)
{
    if (self->state == state)
        return;
    if (self->state == 5 && self->pguard) {
        RemoveSoXa__FP2SOP2XA(self->pguard, &self->xa);
        STEPGUARD *goal = func_00205458(self->pguard, 0xB0);
        if (goal)
            func_0017A8C8(goal, 2);
        if (self->pguard->field_0xFC4)
            func_0012D108(self->pguard->field_0xFC4, D_002A2DE0);
        self->pguard = 0;
    }
    SetGadgetObjState(self, state);
    if (state == 5) {
        QW pos = PosLoWorld(self->ploPos ? self->ploPos : self);
        LO *objects[32];
        int count = CploFindSwObjectsByClass(&B_003DD490, 0x105, 0x38, 0, 32, objects);
        float nearest = D_002C43F4;
        STEPGUARD *best = 0;
        for (int i = 0; i < count; ++i) {
            STEPGUARD *guard = (STEPGUARD *)objects[i];
            if (FCanSetGuardMode(guard, 0xB)) {
                float distance = LaneXMoved(SqrtX(SquaredLength(VectorSub(PosLoWorld(guard), pos))));
                if (distance < nearest) {
                    nearest = distance;
                    best = guard;
                }
            }
        }
        if (best) {
            self->pguard = best;
            self->xa.pwater = (WATER *)self;
            self->xa.pso = best;
            AddSoXa__FP2SOP2XA(best, &self->xa);
            QW velocity = best->GetVelocityVec();
            best->Slot36(VectorScaleX(velocity, VectorFromWord(D_002C43F0)));
            PostGuardStunCommand(best, 0);
        }
    }
}
