// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "vu0inline.h"

extern "C" int FXfKindHasVelocity(int kind);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" QW ConvertXfVec(XF *, XF *, QW);
extern "C" void WakeXf(SO *pso, XF *pxf);
extern "C" void MarkSoOxaDirty(SO *);
extern "C" void WakeSo(SO *);
extern "C" void SetAloRenderedHierarchy(SO *alo, s64 hidden);

extern "C" void SetSoVelocityVec(SO *pso, QW velocity)
{
    XF *pxf = pso->pxfLinear;
    if (pxf && pxf->dof == 1) {
        if (!FXfKindHasVelocity(pxf->kind))
            SetXfKind(pso, pxf, 1);
        int *vel = (int *)&pxf->vel;
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        QW base = pso->GetVelocityVec();
        pxf->vel = ConvertXfVec(0, pxf->pxfParent, VectorSub(velocity, base));
        WakeXf(pso, pxf);
        MarkSoOxaDirty(pso);
        WakeSo(pso);
        SetAloRenderedHierarchy(pso, 0);
    }
}
