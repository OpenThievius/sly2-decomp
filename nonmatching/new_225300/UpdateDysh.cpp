// SPDX-License-Identifier: GPL-3.0-or-later
#include "dysh.h"
#include "stepguard.h"
#include "clock.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void UpdateGadgetObj(GADGETOBJ *);
MATRIX4 *PmatLoWorld(LO *);
QW PosLoWorld(LO *);
void *func_00205458(STEPGUARD *, int);
int func_0017A9C0(void *);
void func_0017A8C8(void *, int);
void func_00209840(void *, const MATRIX3Q *);
void func_0012D108(void *, QW);
int CpdprizeAttractSwDprizes(void *, int, QW, void *, int);
void bevy_camera_follow_activity(void *, int, void *);
extern char B_003DD490, B_002DEB30;
extern float D_002C43B0, D_002C43C0[3], g_2bbb60[2];
}
extern "C" void UpdateDysh(DYSH *self)
{
    UpdateGadgetObj(self);
    int state;
    do {
        state = self->state;
        if (state == 5) {
            STEPGUARD *guard = self->pguard;
            if (!guard) {
                self->SetState(3);
            } else {
                void *goal = func_00205458(guard, 0xB0);
                if (!goal || func_0017A9C0(goal)) {
                    self->SetState(2);
                } else {
                    LO *origin = self->ploPos ? self->ploPos : self;
                    MATRIX3Q mat = *(MATRIX3Q *)PmatLoWorld(origin);
                    func_00209840(&self->pguard->heading, &mat);
                    if (*(int *)((char *)goal + 0x30) != 4) {
                        QW pos = PosLoWorld(origin);
                        float distance = LaneXMoved(SqrtX(SquaredLength(VectorSub(pos, PosLoWorld(self->pguard)))));
                        if (distance < 100.0f)
                            func_0017A8C8(goal, 4);
                    }
                    if (self->pguard->field_0xFC4) {
                        float t = (g_2dded0.t - self->field_0x154) / D_002C43B0;
                        float value = D_002C43C0[0] + t * (D_002C43C0[1] + t * D_002C43C0[2]);
                        if (value < g_2bbb60[0])
                            value = g_2bbb60[0];
                        else if (g_2bbb60[1] < value)
                            value = g_2bbb60[1];
                        func_0012D108(self->pguard->field_0xFC4, QuadFromFloat(value));
                    }
                    if (D_002C43B0 < g_2dded0.t - self->field_0x154) {
                        QW pos = PosLoWorld(self->ploPos);
                        CpdprizeAttractSwDprizes(&B_003DD490, 0x5D, pos, self, 1);
                        self->pguard->Remove();
                        bevy_camera_follow_activity(&B_002DEB30, 0x18, self->pguard);
                        self->SetState(3);
                    }
                }
            }
        }
    } while (self->state != state);
}
