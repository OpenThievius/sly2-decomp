// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
struct PLN
{
    QW plane;
    s32 reserved[2];
    u32 grf;
};
struct BSP
{
    BSP *pbspNeg;
    BSP *pbspPos;
    PLN *ppln;
};
extern "C" s32 bevy_physics_point_118d08(BSP *pbsp, BSP *pbspMax, s32 cpos, QW *apos, s32 *pcLeft, PLN ***pppln)
{
    if (cpos == 0)
    {
        return 1;
    }
    while (pbsp)
    {
        float distanceMax = LaneXMoved(PlaneDistance(pbsp->ppln->plane, apos[0]));
        float distanceMin = distanceMax;
        for (s32 index = 1; index < cpos; index++)
        {
            float distance = LaneXMoved(PlaneDistance(pbsp->ppln->plane, apos[index]));
            distanceMin = distance < distanceMin ? distance : distanceMin;
            distanceMax = distance > distanceMax ? distance : distanceMax;
        }
        if (distanceMin > 0.0001f)
        {
            pbsp = pbsp->pbspPos < pbspMax ? pbsp->pbspPos : 0;
            if (!pbsp)
            {
                return 1;
            }
        }
        else if (distanceMax < -0.0001f)
        {
            pbsp = pbsp->pbspNeg < pbspMax ? pbsp->pbspNeg : 0;
            if (!pbsp)
            {
                return 0;
            }
        }
        else
        {
            BSP *pbspNeg = pbsp->pbspNeg < pbspMax ? pbsp->pbspNeg : 0;
            s32 resultNeg = pbspNeg ? bevy_physics_point_118d08(pbspNeg, pbspMax, cpos, apos, pcLeft, pppln) : 0;
            BSP *pbspPos = pbsp->pbspPos < pbspMax ? pbsp->pbspPos : 0;
            s32 resultPos = pbspPos ? bevy_physics_point_118d08(pbspPos, pbspMax, cpos, apos, pcLeft, pppln) : 1;
            if (resultNeg == resultPos && resultNeg != 2)
            {
                return resultNeg;
            }
            if (*pcLeft <= 0)
            {
                return 1;
            }
            PLN *ppln = pbsp->ppln;
            if (!(ppln->grf & 0x4000))
            {
                PLN **pplnOut = (*pppln)++;
                *pplnOut = ppln;
                ppln->grf |= 0x4000;
            }
            return 2;
        }
    }
    return 1;
}
