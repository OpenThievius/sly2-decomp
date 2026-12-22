// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sohit.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu0class.h"

/* the SOHIT subclass whose vtable holds this as its update slot; only the fields read here */
struct SOHITTURNER : SOHIT {
    /* 0x1C0 */ f32 tTouch;
    u8 unknown_0x1C4[0xC];
    /* 0x1D0 */ LO *ploTarget;
    /* 0x1D4 */ f32 dradTurn;
};

extern "C" {
void UpdateSo(SO *);
QW PosLoWorld(LO *);
float atan2f(float, float);
float RadNormalize__Ff(float);
float GLimitAbs__Fff(float, float);
MATRIX3Q LoadRotateMatrixRad(QW, float);
extern QW g_2a2dc0;
}

extern "C" void func_001801B8(SOHITTURNER *psohit, float dt)
{
    UpdateSo(psohit);
    if (psohit->fTouchQueued == 0 && psohit->tTouch <= g_2dded0.t)
        psohit->Slot82(0);
    if (psohit->ploTarget && psohit->dradTurn != 0.0f) {
        QW posTarget = PosLoWorld(psohit->ploTarget);
        QW dpos = VectorSub(posTarget, PosLoWorld(psohit));
        float radTarget = atan2f(LaneYInGeneralRegister(dpos), LaneX(dpos));
        QW vel = psohit->GetVelocityVec();
        float rad = RadNormalize__Ff(radTarget - atan2f(LaneYInGeneralRegister(vel), LaneX(vel)));
        float radTurn = GLimitAbs__Fff(rad, psohit->dradTurn * g_2dded0.dt);
        MATRIX3Q matApply;
        MATRIX3Q mat;
        matApply = LoadRotateMatrixRad(g_2a2dc0, radTurn);
        psohit->Slot35(TransformVector(vel, matApply.row[0], matApply.row[1], matApply.row[2]));
        mat = TransformRows3(mat, matApply); /* retail: mat is read before anything writes it, as here (the original never set it) */
        psohit->Slot30(&mat);
    }
}
