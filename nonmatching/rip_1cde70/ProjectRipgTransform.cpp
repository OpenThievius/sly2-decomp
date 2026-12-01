#include "sly2.h"
#include "rip.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct RIPGBOUNDS {
    u8 unknown_0x0[0x154];
    f32 dMargin;
    u8 unknown_0x158[0x18];
    QW boundsMin;
    QW boundsMax;
    QW center;
    u32 radius;
};
union BOUNDSBOX { QW q[3]; float f[12]; };

extern "C" void func_001F4B58(SO *);

extern "C" void ProjectRipgTransform(RIPG *pripg)
{
    DLI iterator;
    BOUNDSBOX box;
    VectorHolder half;
    RIPGBOUNDS *pbounds = (RIPGBOUNDS *)pripg;
    PushDli(&iterator, &pripg->rips);
    float *plow = &box.f[0];
    float *phigh = &box.f[4];
    plow[2] = 3.4028235e38f;
    plow[1] = 3.4028235e38f;
    plow[0] = 3.4028235e38f;
    phigh[2] = -3.4028235e38f;
    phigh[1] = -3.4028235e38f;
    phigh[0] = -3.4028235e38f;
    for (RIP *rip = (RIP *)PvStep(&iterator); rip != 0; rip = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float tStart = rip->tStart;
        if (tStart <= now)
            rip->Slot4();
        box.q[0] = VectorMiniXyz(box.q[0], VectorMiniXyz(rip->pos, rip->posPrev));
        box.q[1] = VectorMaxXyz(box.q[1], VectorMaxXyz(rip->pos, rip->posPrev));
    }
    float margin = pbounds->dMargin;
    if (margin != 0.0f) {
        box.f[8] = margin;
        box.f[10] = margin;
        box.f[9] = margin;
        box.q[0] = VectorSub(box.q[0], box.q[2]);
        box.q[1] = VectorSub(box.q[1], box.q[2]);
    }
    if (pripg->poxa != 0) {
        half = VectorHolderFromFloat(0.5f);
        QW highValue = box.q[1];
        QW lowValue = box.q[0];
        QW center = BlendX(half.m_q, lowValue, half.m_q, highValue);
        box.q[2] = center;
        pbounds->boundsMin = lowValue;
        pbounds->boundsMax = highValue;
        pbounds->radius = VectorWordX(SqrtX(SquaredLength(VectorSub(center, highValue))));
        pbounds->center = center;
        func_001F4B58(pripg);
    }
    PopDli(&iterator);
}
