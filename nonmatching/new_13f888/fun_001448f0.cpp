// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct POSITIONSTATE {
    void *object;
    u8 unknown_0x4[0xC];
    QW position;
    union { float distance; u32 distanceWord; };
    float time;
    int state;
};
extern "C" {
extern float D_002BD2D0;
extern float D_002BD2D8[2];
QW PosLoWorld(void *);
void func_001448F0(POSITIONSTATE *self, QW position)
{
    if (self->state != 0)
        return;
    float distance = LaneXMoved(SqrtX(SquaredLength(VectorSub(self->position, position))));
    int near = distance < D_002BD2D8[0];
    if (near == 0) {
        self->position = position;
        QW world = PosLoWorld(self->object);
        QW distance = SqrtX(SquaredLength(VectorSub(world, self->position)));
        float time = g_2dded0.t + D_002BD2D0;
        self->distanceWord = VectorWordX(distance);
        self->time = time;
    }
}
}
/* The vector operations match. The loads of the clock and time offset are scheduled before the
   second vector chain; retail schedules them within it. */
