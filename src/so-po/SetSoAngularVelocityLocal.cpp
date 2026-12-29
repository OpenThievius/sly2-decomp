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

extern "C" void SetSoAngularVelocityLocal(SO *pso, QW velocity)
{
    if (!FXfKindHasVelocity(pso->pxfAngular->kind))
        SetXfKind(pso, pso->pxfAngular, 1);
    XF *pxf = pso->pxfAngular;
    pxf->vel = ConvertXfVec(pso->pxfRoot, pxf->pxfParent, velocity);
    WakeXf(pso, pso->pxfAngular);
    MarkSoOxaDirty(pso);
    WakeSo(pso);
    SetAloRenderedHierarchy(pso, 0);
}
