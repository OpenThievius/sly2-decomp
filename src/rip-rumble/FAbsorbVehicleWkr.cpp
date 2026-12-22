// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vehicle.h"
#include "wkr.h"
#include "lm.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
int FAbsorbSoWkr(SO *pso, WKR *pwkr);
void UpdateVehicleHpBlot(VEHICLE *pvehicle);
void SetVehicleState(VEHICLE *pvehicle, int state);
float GRandInRange(float gMin, float gMax);
QW SetVectorCylind__FP6VECTORfff(float rad, float sXY, float sZ);
QW PosLoWorld(LO *plo);
extern QW g_2a2dc0; /* the up axis */
extern QW g_2a2da0; /* the x axis */
extern LM D_002C21D0; /* kick from a hit: horizontal speed */
extern LM D_002C21D8; /* vertical speed */
extern LM D_002C21E0; /* spin */
extern LM D_002C21E8; /* push away from the source: speed */
extern LM D_002C21F0; /* vertical speed */
extern LM D_002C21F8; /* spin about the horizontal axis */
extern LM D_002C2200; /* spin about the up axis */
}

/* a scale in lane x of a quadword that has its own stack slot */
union VU_SCALE {
    QW q;
    VECTOR v;
};

/* the unit vector along `vector`, or `fallback` when it is too short */
static inline void NormalizeOrFallback(QW *presult, QW vector, QW fallback)
{
    QW length = SqrtX(DotProduct(vector, vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
}

/* the vector of length `scale` along `vector`, or along `fallback` when `vector` is too short */
static inline QW VectorOfLength(QW scale, QW vector, QW fallback)
{
    QW unit;
    NormalizeOrFallback(&unit, vector, fallback);
    return VectorScaleX(unit, scale);
}

extern "C" int FAbsorbVehicleWkr(VEHICLE *pvehicle, WKR *pwkr)
{
    if (FAbsorbSoWkr(pvehicle, pwkr) == 0)
        return 0;
    int hp = pvehicle->hp + pwkr->damage;
    if (hp < 0)
        hp = 0;
    pvehicle->hp = hp;
    UpdateVehicleHpBlot(pvehicle);
    if (pvehicle->hp == 0)
        SetVehicleState(pvehicle, 3);

    VectorHolder dvelLinear, dvelAngular;
    dvelLinear.m_q = VectorZero();
    dvelAngular.m_q = VectorZero();
    switch (pwkr->grftak) {
    case 0x100: {
        float rad = GRandInRange(-3.1415927f, 3.1415927f);
        float sXY = GRandInRange(D_002C21D0.gMin, D_002C21D0.gMax);
        float sZ = GRandInRange(D_002C21D8.gMin, D_002C21D8.gMax);
        dvelLinear.m_q = SetVectorCylind__FP6VECTORfff(rad, sXY, sZ);
        VU_SCALE spin;
        spin.q = VectorFromFloat(GRandInRange(D_002C21E0.gMin, D_002C21E0.gMax));
        dvelAngular.m_q = VectorOfLength(spin.q, CrossProduct(g_2a2dc0, dvelLinear.m_q), g_2a2da0);
        break;
    }
    case 0x1000: {
        QW posVehicle = PosLoWorld(pvehicle);
        QW offset = VectorSub(posVehicle, PosLoWorld(pwkr->psoSource));
        QW horizontal = VectorSub(offset, VectorScaleX(g_2a2dc0, DotProduct(offset, g_2a2dc0)));
        QW direction;
        NormalizeOrFallback(&direction, horizontal, g_2a2da0);
        QW push = VectorHolderMoveFloat(GRandInRange(D_002C21E8.gMin, D_002C21E8.gMax)).m_q;
        QW lift = VectorHolderFromFloat(GRandInRange(D_002C21F0.gMin, D_002C21F0.gMax)).m_q;
        dvelLinear.m_q = BlendX(push, direction, lift, g_2a2dc0);
        QW tumble = VectorHolderMoveFloat(GRandInRange(D_002C21F8.gMin, D_002C21F8.gMax)).m_q;
        QW axis = CrossProduct(g_2a2dc0, direction);
        QW twist = VectorHolderFromFloat(GRandInRange(D_002C2200.gMin, D_002C2200.gMax)).m_q;
        dvelAngular.m_q = BlendX(tumble, axis, twist, g_2a2dc0);
        break;
    }
    }
    pvehicle->Slot35(VectorAdd(pvehicle->GetVelocityVec(), dvelLinear.m_q));
    pvehicle->Slot36(VectorAdd(pvehicle->Slot34(), dvelAngular.m_q));
    return 1;
}
