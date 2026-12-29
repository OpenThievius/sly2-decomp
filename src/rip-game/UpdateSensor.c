/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "guard.h"

void UpdateLo(struct LO *object);
void UpdateSensorEntries(struct SENSOR *sensor);

/* The sensor's update: the LO's, then the state of every object it watches. */
void UpdateSensor(struct SENSOR *sensor) {
    UpdateLo((struct LO *)sensor);
    UpdateSensorEntries(sensor);
}
