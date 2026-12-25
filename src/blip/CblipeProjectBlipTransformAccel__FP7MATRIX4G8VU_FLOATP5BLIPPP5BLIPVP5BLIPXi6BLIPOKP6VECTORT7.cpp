// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "microprograms.h"
extern "C" float RadNormalize__Ff(float);
extern float g_2dded0; /* the clock's time */

#define BLIP_KIND_SPINNING 2

/* Moves the particles of one chunk a step with the vector unit, packs the live ones together and widens the bounds; returns how many
   expired. The w of a velocity is the time its particle expires. */
extern "C" int CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(MATRIX4 *velocityStep, QW stepSeconds, VECTOR *positions, VECTOR *velocities, BLIPROW *rows, int count,
                                    int spriteKind, QW *boundsMin, QW *boundsMax)
{
    int expired = 0;
    int kept = -1;
    LoadBlipFrame(*velocityStep, stepSeconds, *boundsMax, *boundsMin);
    float now = g_2dded0;
    for (int index = 0; index < count; index++) {
        if (velocities[index].w <= now) {
            expired++;
            continue;
        }
        StartBlip(*(QW *)&velocities[index], *(QW *)&positions[index]);
        kept++;
        *(QW *)&rows[kept] = *(QW *)&rows[index];
        if (spriteKind == BLIP_KIND_SPINNING)
            rows[kept].spin = RadNormalize__Ff(rows[index].spin + rows[index].angle * LaneX(stepSeconds));
        WaitBlip();
        StoreBlip((QW *)&velocities[kept], (QW *)&positions[kept]);
    }
    StoreBlipBounds(boundsMax, boundsMin);
    return expired;
}
