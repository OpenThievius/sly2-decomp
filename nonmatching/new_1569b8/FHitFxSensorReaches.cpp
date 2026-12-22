// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct Sensor_156FE8 { char pad0[0x50]; s32 busy; float reach; char lm[1]; };
struct Probe_156FE8 { char pad0[0x14]; Sensor_156FE8 *sensor; char pad18[0x8]; QW position; };
struct HitFx_156FE8 { char pad0[0x28]; u64 flags; };

extern "C" {
QW PosLoWorld(HitFx_156FE8 *hit);
int FCheckLm__FP2LMf(void *lm, float value);

int FHitFxSensorReaches(HitFx_156FE8 *hit, Probe_156FE8 *probe)
{
    if (((hit->flags >> 60) & 1) == 0)
        return 0;
    Sensor_156FE8 *sensor = probe->sensor;
    if (sensor->busy == 0) {
        QW world = PosLoWorld(hit);
        QW delta = VectorSub(world, probe->position);
        if (FCheckLm__FP2LMf(sensor->lm, LaneZInGeneralRegister(delta)) != 0) {
            float length = LaneX(SqrtX(DotProductXy(delta, delta)));
            int inside = length < sensor->reach;
            if (inside)
                return 1;
        }
        return 0;
    }
    return 0;
}
}
