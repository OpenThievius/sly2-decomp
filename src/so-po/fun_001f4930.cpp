#include "sly2.h"
#include "xf.h"
#include "so.h"
extern "C" int FXfKindHasVelocity(int kind);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" QW ConvertXfVec(XF *, XF *, QW);
extern "C" void WakeXf(SO *pso, XF *pxf);
extern "C" void MarkSoOxaDirty(SO *);
extern "C" void func_001F5078(SO *);
extern "C" void func_001F8668(SO *alo, s64 hidden);

extern "C" void func_001F4930(SO *pso, QW velocity)
{
    if (!FXfKindHasVelocity(pso->pxfAngular->kind))
        SetXfKind(pso, pso->pxfAngular, 1);
    XF *pxf = pso->pxfAngular;
    pxf->vel = ConvertXfVec(pso->pxfRoot, pxf->pxfParent, velocity);
    WakeXf(pso, pso->pxfAngular);
    MarkSoOxaDirty(pso);
    func_001F5078(pso);
    func_001F8668(pso, 0);
}
