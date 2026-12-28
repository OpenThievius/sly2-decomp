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

extern "C" void func_001F4898(SO *pso, QW velocity)
{
    if (!FXfKindHasVelocity(pso->pxfLinear->kind))
        SetXfKind(pso, pso->pxfLinear, 1);
    XF *pxf = pso->pxfLinear;
    pxf->vel = ConvertXfVec(pso->pxfRoot, pxf->pxfParent, velocity);
    WakeXf(pso, pso->pxfLinear);
    MarkSoOxaDirty(pso);
    func_001F5078(pso);
    func_001F8668(pso, 0);
}
