/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SENSOR_GEOM_API_H
#define SLY2_SENSOR_GEOM_API_H

struct TASK;

extern "C" {
void LeaveTaskIfCurrent(struct TASK *task);
}

#endif
