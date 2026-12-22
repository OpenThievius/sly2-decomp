// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "pathzone.h"
#include "lsg.h"
#include "vu0class.h"
extern "C" void Obstacle_UpdatePlanes(OBSTACLE *obstacle);
extern "C" void *memset(void *, int, unsigned);
extern float D_002C0AB4;
extern "C" int ClsgClipEdgeToObstacle(OBSTACLE *pobstacle, QW pos0, QW pos1, int clsgMax, LSG *alsg)
{
    Obstacle_UpdatePlanes(pobstacle);
    QW plane, planeEnter, planeExit;
    planeExit = planeEnter = VectorZero();
    float uEnter = 0.0f;
    float uExit = 1.0f;
    for (int iplane = 0; iplane < pobstacle->ccv - 1; iplane++) {
        plane = ((QW *)pobstacle->pplanes)[iplane];
        float distance0 = LaneXMoved(PlaneDistance(plane, pos0));
        float distance1 = LaneXMoved(PlaneDistance(plane, pos1));
        float epsilon = D_002C0AB4;
        distance0 += epsilon;
        distance1 += epsilon;
        if (distance0 < 0.0f && distance1 < 0.0f)
            continue;
        if (distance0 > 0.0f && distance1 > 0.0f) {
            uEnter = uExit = 0.0f;
            break;
        }
        float u = distance0 / (distance0 - distance1);
        if (distance0 < 0.0f) {
            uExit = uExit < u ? uExit : u;
            planeExit = plane;
        } else {
            uEnter = uEnter > u ? uEnter : u;
            planeEnter = plane;
        }
        if (uExit <= uEnter)
            break;
    }
    int clsg = 0;
    if (uExit <= uEnter && clsg < clsgMax) {
        LSG *plsg = &alsg[clsg++];
        memset(plsg, 0, sizeof(LSG));
        plsg->apos[0] = pos0;
        plsg->apos[1] = pos1;
        plsg->as[0] = 0.0f;
        plsg->as[1] = 1.0f;
    } else {
        if (uEnter > 0.0f && clsg < clsgMax) {
            LSG *plsg = &alsg[clsg++];
            memset(plsg, 0, sizeof(LSG));
            plsg->apos[0] = pos0;
            plsg->apos[1] = BlendX(VectorHolderFromFloat(1.0f - uEnter).m_q, pos0, VectorHolderFromFloat(uEnter).m_q, pos1);
            plsg->anormal[1] = VectorSub(VectorZero(), planeEnter);
            plsg->as[0] = 0.0f;
            plsg->as[1] = uEnter;
            plsg->aiface[1] = (int)pobstacle;
        }
        if (uExit < 1.0f && clsg < clsgMax) {
            LSG *plsg = &alsg[clsg++];
            memset(plsg, 0, sizeof(LSG));
            plsg->apos[0] = BlendX(VectorHolderFromFloat(1.0f - uExit).m_q, pos0, VectorHolderFromFloat(uExit).m_q, pos1);
            plsg->apos[1] = pos1;
            plsg->anormal[0] = VectorSub(VectorZero(), planeExit);
            plsg->as[0] = uExit;
            plsg->as[1] = 1.0f;
            plsg->aiface[0] = (int)pobstacle;
        }
    }
    return clsg;
}
