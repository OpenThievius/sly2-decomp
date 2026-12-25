/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "guard.h"

void UpdateLo(struct LO *object);
void func_00153DE0(struct SENSOR *sensor);

/* The sensor's update: the LO's, then the state of every object it watches. */
void func_00153DB0(struct SENSOR *sensor) {
    UpdateLo((struct LO *)sensor);
    func_00153DE0(sensor);
}
