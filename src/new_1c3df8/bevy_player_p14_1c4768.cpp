// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "joy.h"
// Turns vec by the rows of the joystick matrix, takes (-y, z) of the result as a direction in the xy plane and normalizes it; a near-zero
// one gives g_2a2db0
extern QW g_2a2db0;
extern "C" QW bevy_player_p14_1c4768(JOY *pvjoy, QW vec)
{
    QW fallback = g_2a2db0;
    QW *rows = (QW *)pvjoy->mat;
    QW dots = RowDots(rows[0], rows[1], rows[2], vec);
    VECTOR lanes;
    *(QW *)&lanes = dots;
    lanes.x = -lanes.y;
    lanes.y = lanes.z;
    lanes.z = 0.0f;
    QW direction = *(QW *)&lanes;
    QW result = SqrtX(SquaredLength(direction));
    if (LaneX(result) < 0.0001f)
        result = fallback;
    else
        result = ScaleByReciprocalX(direction, result);
    return result;
}
