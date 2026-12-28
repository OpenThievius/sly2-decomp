// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gamesave.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "tank.h"
#include "guard.h"
#include "sw.h"
#include "cref.h"
#include "clock.h"
/* one aggregate: the order of its members is the order of the stack slots */
struct AIMLOCALS { MATRIX3Q rotation; MATRIX3Q lookAt; float pan; float tilt; };
struct SMP;
extern "C" {
extern SW g_sw;
extern unsigned int D_002C4408[4]; /* src/data/new_225aa8.cpp; GSmooth reads it as an SMP */
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3 *mat, float *pan, float *tilt);
float GLimitAbs__Fff(float, float);
float GLimitLm__FP2LMf(LM *, float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void LoadLookAtMatrix(MATRIX3Q *, QW);
struct LO;
s128 PosLoWorld(LO *plo);
struct LOOKATGOAL;
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
/* turns the barrel onto the aimed object, or from the sticks, within the pan and tilt limits */
void UpdateTankAim(TANK *self) {
    if (self->ploAim != 0 && self->fAim != 0) {
        AIMLOCALS l;
        MATRIX3Q *plookAt = &l.lookAt;
        QW targetPosition = PosLoWorld(self->ploAim);
        QW direction = VectorSub(targetPosition, PosLoWorld(self));
        LoadLookAtMatrix(plookAt, direction);
        l.rotation = l.lookAt;
        DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)&l.rotation, &l.pan, &l.tilt);
        self->panRate = l.pan - self->pan;
        self->pan = l.pan;
        self->tiltRate = l.tilt - self->tilt;
        self->tilt = l.tilt;
    } else if (self->pjoy != 0) {
        float stickX = GLimitAbs__Fff(self->pstick()->xLeft + self->pstick()->xRight, 1.0f);
        float stickY = GLimitAbs__Fff(self->pstick()->yLeft, 1.0f);
        float skill = self->skill;
        float scale = (((1.0f - skill) * 0.5f) + skill) * 10.0f;
        float panAccel = -stickX * stickX * stickX * scale;
        float limit = skill * 1.3f;
        if (panAccel * self->panRate <= 0.0f) {
            self->panRate = 0.0f;
        }
        float tiltAccel = stickY * stickY * stickY * scale;
        if (RefGetGameSaveValue(g_sw.psavepathReverseAim, &g_savedata).m_tag.m_n == 0) {
            tiltAccel = -tiltAccel;
        }
        if (tiltAccel * self->tiltRate <= 0.0f) {
            self->tiltRate = 0.0f;
        }
        self->panRate = GSmooth__FfffP3SMPPf(self->panRate, 0.0f, g_2dded0.dt, (SMP *)D_002C4408, 0);
        self->tiltRate = GSmooth__FfffP3SMPPf(self->tiltRate, 0.0f, g_2dded0.dt, (SMP *)D_002C4408, 0);
        self->panRate = GLimitAbs__Fff(self->panRate + panAccel * g_2dded0.dt, limit * 0.9f);
        self->tiltRate = GLimitAbs__Fff(self->tiltRate + tiltAccel * g_2dded0.dt, limit * 0.8f);
        self->pan += self->panRate * g_2dded0.dt;
        self->tilt += self->tiltRate * g_2dded0.dt;
    }
    self->pan = GLimitLm__FP2LMf(&self->lmPan, self->pan);
    self->tilt = GLimitLm__FP2LMf(&self->lmTilt, self->tilt);
    if (self->fRotAct != 0) {
        union VU_VECTOR { QW q; VECTOR v; } vector;
        vector.q = VectorFromFloats3(0.0f, -self->tilt, self->pan);
        SetAct1Target((LOOKATGOAL *)self->pact, vector.q);
    }
}
}
