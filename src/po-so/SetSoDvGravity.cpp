#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "phys.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void func_001F5078(SO *);
extern "C" void SetSoDvGravity(SO *so, QW gravity)
{
    if (so->pphys) {
        XF *xf = so->pxfLinear;
        if (xf->pactFirst == 0) {
            if (xf->kind != 2)
                SetXfKind(so, xf, 1);
        }
        so->pphys->dvGravity = gravity;
        func_001F5078(so);
    }
}
