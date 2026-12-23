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
static inline QW PlaneDistanceByReference(const QW &plane, const QW &point)
{
    return PlaneDistance(plane, point);
}
static inline VectorHolder PlaneOf(OBSTACLE *pobstacle, int iplane)
{
    VectorHolder holder;
    holder.m_q = ((QW *)pobstacle->pplanes)[iplane];
    return holder;
}
extern "C" int ClsgClipEdgeToObstacle(OBSTACLE *pobstacle, QW pos0, QW pos1, int clsgMax, LSG *alsg)
{
    QW planeEnter, planeExit;
    float uEnter, uExit;
    Obstacle_UpdatePlanes(pobstacle);
    planeEnter = VectorZero();
    uEnter = 0.0f;
    planeExit = planeEnter;
    uExit = 1.0f;
    for (int iplane = 0; iplane < pobstacle->ccv - 1; iplane++)
    {
        VectorHolder holder = PlaneOf(pobstacle, iplane);
        QW plane = holder.m_q;
        float distance0 = LaneXMoved(PlaneDistanceByReference(plane, pos0));
        float distance1 = LaneXMoved(PlaneDistanceByReference(plane, pos1));
        float epsilon = D_002C0AB4;
        distance0 += epsilon;
        distance1 += epsilon;
        if (distance0 < 0.0f && distance1 < 0.0f)
            continue;
        if (distance0 > 0.0f && distance1 > 0.0f)
        {
            uEnter = uExit = 0.0f;
            break;
        }
        float u = distance0 / (distance0 - distance1);
        if (distance0 < 0.0f)
        {
            uExit = uExit < u ? uExit : u;
            planeExit = plane;
        }
        else
        {
            uEnter = uEnter > u ? uEnter : u;
            planeEnter = holder.m_q;
        }
        if (uExit <= uEnter)
            break;
    }
    LSG *plsg;
    int clsg = 0;
    if (uExit <= uEnter && clsg < clsgMax)
    {
        plsg = &alsg[clsg++];
        memset(plsg, 0, sizeof(LSG));
        plsg->apos[0] = pos0;
        plsg->apos[1] = pos1;
        plsg->as[0] = 0.0f;
        plsg->as[1] = 1.0f;
    }
    else
    {
        if (uEnter > 0.0f && clsg < clsgMax)
        {
            plsg = &alsg[clsg++];
            memset(plsg, 0, sizeof(LSG));
            plsg->apos[0] = pos0;
            plsg->apos[1] = BlendX(VectorHolderFromFloat(1.0f - uEnter).m_q, pos0, VectorHolderFromFloat(uEnter).m_q, pos1);
            plsg->anormal[1] = VectorSub(VectorZero(), planeEnter);
            plsg->as[0] = 0.0f;
            plsg->as[1] = uEnter;
            plsg->aiface[1] = (int)pobstacle;
        }
        if (uExit < 1.0f && clsg < clsgMax)
        {
            plsg = &alsg[clsg++];
            memset(plsg, 0, sizeof(LSG));
            plsg->apos[0] = BlendX(VectorHolderFromFloat(1.0f - uExit).m_q, pos0, VectorHolderFromFloat(uExit).m_q, pos1);
            plsg->anormal[0] = VectorSub(VectorZero(), planeExit);
            plsg->apos[1] = pos1;
            plsg->as[0] = uExit;
            plsg->as[1] = 1.0f;
            plsg->aiface[0] = (int)pobstacle;
        }
    }
    return clsg;
}
