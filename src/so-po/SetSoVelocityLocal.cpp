#include "sly2.h"
#include "xf.h"
#include "so.h"
extern "C" int FXfKindHasVelocity(int kind);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" QW ConvertXfVec(XF *, XF *, QW);
extern "C" void WakeXf(SO *pso, XF *pxf);
extern "C" void MarkSoOxaDirty(SO *);
extern "C" void WakeSo(SO *);
extern "C" void SetAloRenderedHierarchy(SO *alo, s64 hidden);

extern "C" void SetSoVelocityLocal(SO *pso, QW velocity)
{
    if (!FXfKindHasVelocity(pso->pxfLinear->kind))
        SetXfKind(pso, pso->pxfLinear, 1);
    XF *pxf = pso->pxfLinear;
    pxf->vel = ConvertXfVec(pso->pxfRoot, pxf->pxfParent, velocity);
    WakeXf(pso, pso->pxfLinear);
    MarkSoOxaDirty(pso);
    WakeSo(pso);
    SetAloRenderedHierarchy(pso, 0);
}
