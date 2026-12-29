// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "laser.h"
#include "xp.h"
#include "vehicle.h"

struct CANDIDATELIST; /* the type this function's symbol names: the list is a VEHICLEWHEEL */

/* the wheel's contact with the largest gScale, or 0 */
extern "C" XP *PxpFindDeepestWheelContact(void *self, CANDIDATELIST *list) {
    VEHICLEWHEEL *wheel = (VEHICLEWHEEL *)list;
    float gScaleBest = -3.4028235e38f;
    XP *pxpBest = 0;
    for (XP *pxp = (XP *)wheel->pxps; pxp != 0; pxp = pxp->pxpNext) {
        float gScale = pxp->gScale;
        if (gScaleBest < gScale) {
            gScaleBest = gScale;
            pxpBest = pxp;
        }
    }
    return pxpBest;
}
