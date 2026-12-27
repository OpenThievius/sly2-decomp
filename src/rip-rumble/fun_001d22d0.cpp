// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "swfind.h"
#include "vehicle.h"
#include "ammopickup.h"
#include "clq.h"

extern SW B_003DD490;
extern "C" {
extern const float RO_FLT_002A7810;
extern CLQ g_2c20c0;
struct LO;
s128 PosLoWorld(LO *plo);
/* the ammunition pickup it goes for: the best by distance plus its slot's bias, the current one's distance passed through g_2c20c0 */
LO *func_001D22D0(VEHICLE *vehicle)
{
    LO *found[16];
    LO *best = 0;
    QW posSelf = PosLoWorld(vehicle);
    int count = CploFindSwObjectsByClass(&B_003DD490, 0x105, 0x6C, 0, 0x10, found);
    float bestScore = RO_FLT_002A7810;
    for (int index = 0; index < count; index++) {
        LO *object = found[index];
        QW posObject = PosLoWorld(object);
        float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(posObject, posSelf))));
        if (object == vehicle->ploChase)
            distance = g_2c20c0.g0 + distance * (g_2c20c0.g1 + distance * g_2c20c0.g2);
        distance += vehicle->aammo[((AMMOPICKUP *)object)->iammo].bias;
        if (distance < bestScore) {
            bestScore = distance;
            best = object;
        }
    }
    return best;
}
}
