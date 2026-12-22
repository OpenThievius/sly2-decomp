// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "xf.h"
#include "sw.h"
#include "xp.h"
#include "vehicle.h"

struct SMP;
extern SW B_003DD490;

union VEHICLEQUAD { QW q; VECTOR v; };

/* the drive words of VEHICLE between 0x540 and 0x554 (func_001D2150's view) */
struct VEHICLEDRIVE {
    u8 unknown_0x0[0x550];
    /* 0x550 */ f32 speedGoal;
};

extern "C" {
extern QW g_2a2dc0, g_2a2db0;
extern float D_002C21CC;
extern SMP D_002C21A0, D_002C21B0, D_002C21C0;
QW bevy_camera_follow_track_heading_weight(void *, VEHICLE *, QW);
QW ConvertXfPos(XF *, XF *, QW);
XP *func_001D2DD0(VEHICLE *, VEHICLEWHEEL *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
float RadNormalize__Ff(float);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
void UpdateAloXfWorld(VEHICLE *);
void func_001F3C70(VEHICLE *);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
}

/* the rows of right each rotated by the three rows of left */
static inline MATRIX3Q MultiplyRotations(const MATRIX3Q &left, const MATRIX3Q &right) return product
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(right.row[0], left.row[0], left.row[1], left.row[2]);
    product.row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(right.row[1], left.row[0], left.row[1], left.row[2]);
    product.row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(right.row[2], left.row[0], left.row[1], left.row[2]);
    product.row[2] = result.row[2];
}

extern "C" void func_001D41F8(VEHICLE *vehicle)
{
    VEHICLEQUAD velocity;
    velocity.q = bevy_camera_follow_track_heading_weight(0, vehicle, vehicle->GetVelocityVec());
    for (int iwheel = 0; iwheel < vehicle->cwheel; iwheel++) {
        VEHICLEQUAD pos;
        VEHICLEWHEEL *wheel = (VEHICLEWHEEL *)&vehicle->awheel[iwheel];
        pos.q = ConvertXfPos(0, vehicle->pxfRoot, wheel->pxf->matWorld.row[3]);
        pos.v.x = wheel->posRest.x;
        pos.v.y = wheel->posRest.y;
        XP *contact = func_001D2DD0(vehicle, wheel);
        float zTarget;
        if (contact != 0) {
            float zContact = ((VECTOR *)&wheel->pos)->z + contact->gScale;
            if (pos.v.z < zContact) {
                pos.v.z = zContact;
                goto placed;
            }
            zTarget = zContact;
        } else {
            zTarget = ((VECTOR *)&wheel->pos)->z;
        }
        GSmooth__FfffP3SMPPf(pos.v.z, zTarget, g_2dded0.dt, &D_002C21A0, 0);
        pos.v.z = zTarget;
    placed:
        pos.q = ConvertXfPos(vehicle->pxfRoot, wheel->pxf->pxfParent, pos.q);
        float dradGoal;
        if (iwheel < 2)
            dradGoal = 0.0f;
        else
            dradGoal = ((VEHICLEDRIVE *)vehicle)->speedGoal / wheel->radius;
        if (contact != 0) {
            float dradRoll = velocity.v.x / wheel->radius;
            if ((0.0f < dradGoal && dradRoll < D_002C21CC * dradGoal) || (dradGoal < 0.0f && D_002C21CC * dradGoal < dradRoll))
                wheel->dradSpin = GSmooth__FfffP3SMPPf(wheel->dradSpin, D_002C21CC * dradGoal, g_2dded0.dt, &D_002C21B0, 0);
            else
                wheel->dradSpin = dradRoll;
        } else {
            float dt = g_2dded0.dt;
            SMP *psmp = __builtin_fabsf(wheel->dradSpin) < __builtin_fabsf(dradGoal) ? &D_002C21B0 : &D_002C21C0;
            wheel->dradSpin = GSmooth__FfffP3SMPPf(wheel->dradSpin, dradGoal, dt, psmp, 0);
        }
        float dtFrame = g_2dded0.dt;
        wheel->radSpin = RadNormalize__Ff(wheel->radSpin + wheel->dradSpin * dtFrame);
        MATRIX3Q mat;
        mat = MultiplyRotations(LoadRotateMatrixRad(g_2a2dc0, wheel->radSteer), LoadRotateMatrixRad(g_2a2db0, wheel->radSpin));
        MATRIX4 *local = &wheel->pxf->mat;
        __as__6VECTORG9VU_VECTOR(&local->row[3], pos.q);
        local->row[0] = mat.row[0];
        local->row[1] = mat.row[1];
        local->row[2] = mat.row[2];
        local->mat[2][3] = 0.0f;
        local->mat[1][3] = 0.0f;
        local->mat[0][3] = 0.0f;
        local->mat[3][3] = 1.0f;
        int generation = ++B_003DD490.generation;
        wheel->pxf->generation = generation;
    }
    UpdateAloXfWorld(vehicle);
    func_001F3C70(vehicle);
}
