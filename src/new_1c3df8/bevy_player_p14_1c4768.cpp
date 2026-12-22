// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "joy.h"
// a 3x3 block of the joystick matrix applied to vec, then the direction normalized in xy-flipped lanes; a near-zero result gives the default quad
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
    QW length = SqrtX(SquaredLength(direction));
    if (LaneX(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(direction, length);
    return length;
}
