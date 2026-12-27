// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "guard.h"
extern "C" {

/* Returns every watched object to the not sensed state, as of now. */
void ResetSensorStates(SENSOR *sensor) {
    for (s32 index = 0; index < sensor->centry; index++) {
        sensor->aentry[index].state = 0;
        sensor->aentry[index].tState = g_2dded0.t;
    }
}

}
