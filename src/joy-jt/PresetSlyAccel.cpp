// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly.h"
#include "phys.h"
#include "asega.h"
#include "matrix3q.h"
#include "clock.h"

enum OID { OID_NIL = -1 };

extern "C" {
void AddSoGravityAcceleration(SO *);
void PresetStepAccel(SLY *);
void bevy_player_p18_gadget_glide_force(void *);
void PresetJtAccelZap(void *);
void PresetJtOrbitAccel(void *);
QW func_00204E38(void *plo, ASEGA *pasega, float t);
void AddSoAcceleration(SO *, QW);
QW LimitVectorLength__FP6VECTORfT0(QW vector, float maximum);
MATRIX3Q *PmatLoWorld(LO *);
float SProjectVector__FP6VECTORT0(QW vector, QW axis, QW *palong, QW *pacross);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
extern float D_002BF288;
extern float D_002BF28C;
extern float D_002BF290;
extern float D_002BF294;
extern QW g_2a2dc0;
}
void PresetJtAccelHang(JT *);
void PresetJtAccelHide(JT *);
void PresetJtAccelPipe(JT *);
float TFindAsegLabel(ASEG *paseg, OID oid);

/* v without its part along the up axis */
static inline QW Flatten(QW v)
{
    return VectorSub(v, VectorScaleX(g_2a2dc0, DotProduct(v, g_2a2dc0)));
}

/* PresetSlyAccel (slot 70): the step's or gravity's acceleration, then the one the state adds: the part's own function, the animation's
   velocity (state 14) or a friction that turns the velocity with the body (state 24) */
void PresetSlyAccel(SLY *self)
{
    switch (self->jts) {
    case 3:
    case 8:
        AddSoGravityAcceleration(self);
        break;
    case 21:
    case 22:
        break;
    default:
        PresetStepAccel(self);
        break;
    }
    switch (self->jts) {
    case 3:
        PresetJtAccelHang(self);
        break;
    case 8:
        PresetJtAccelPipe((JT *)self->PvPipe());
        break;
    case 2:
        bevy_player_p18_gadget_glide_force(self->PvJmp());
        break;
    case 4:
        PresetJtAccelZap(self->PvZap());
        break;
    case 7:
        PresetJtAccelHide((JT *)self->PvAttach());
        break;
    case 6:
        PresetJtOrbitAccel(self->PvPart1FF0());
        break;
    case 14: {
        VECTOR velocity;
        VECTOR velocityGoal;
        *(QW *)&velocity = self->GetVelocityVec();
        *(QW *)&velocityGoal = func_00204E38(self, (ASEGA *)self->field_0x1030, ((ASEGA *)self->field_0x1030)->tLocal);
        if (TFindAsegLabel(self->pasegThrow, (OID)0x16D) > ((ASEGA *)self->field_0x1030)->tLocal) {
            QW gravity = self->pphys->dvGravity;
            VectorHolder scale = VectorHolderFromFloat(-1.0f);
            AddSoAcceleration(self, VectorScaleX(gravity, scale.m_q));
        } else {
            velocityGoal.z = velocity.z;
        }
        QW difference = VectorSub(*(QW *)&velocityGoal, *(QW *)&velocity);
        QW accel = ScaleByReciprocalX(difference, VectorHolderFromMemory(g_2dded0.dt).m_q); // retail: lw rX,off(rX); qmtc2.ni rX
        AddSoAcceleration(self, LimitVectorLength__FP6VECTORfT0(accel, D_002BF288));
        break;
    }
    case 24:
        if (self->field_0x18D0 == 13) {
            VECTOR along;
            VECTOR across;
            QW velocity = self->GetVelocityVec();
            QW spin = self->Slot34();
            MATRIX3Q mat = *PmatLoWorld(self);
            float speed = SProjectVector__FP6VECTORT0(velocity, mat.row[0], (QW *)&along, (QW *)&across);
            *(QW *)&along = VectorScaleX(mat.row[0], VectorHolderFromFloat(speed - D_002BF290 * g_2dded0.dt).m_q);
            *(QW *)&across = VectorScaleX(*(QW *)&across, VectorHolderFromFloat(1.0f - D_002BF294 * g_2dded0.dt).m_q);
            MATRIX3Q turn;
            turn = LoadRotateMatrixRad(g_2a2dc0, LaneZInGeneralRegister(spin) * g_2dded0.dt);
            QW velocityGoal = TransformVector(VectorAdd(*(QW *)&along, *(QW *)&across), turn.row[0], turn.row[1], turn.row[2]);
            QW difference = VectorSub(velocityGoal, velocity);
            QW accel = Flatten(ScaleByReciprocalX(difference, VectorHolderFromMemory(g_2dded0.dt).m_q)); // retail: lw rX,off(rX); qmtc2.ni rX
            AddSoAcceleration(self, LimitVectorLength__FP6VECTORfT0(accel, D_002BF28C));
        }
        break;
    }
}
