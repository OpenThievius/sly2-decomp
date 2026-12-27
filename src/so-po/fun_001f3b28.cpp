// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "grfentry.h"
struct LO;
extern "C" s32 FIsLoInWorld(LO *lo);
extern "C" void AddAloToRenderTree(SO *);
extern "C" void RemoveAloFromRenderTree(SO *);
union GRFSW
{
    u32 grf;
    GRFENTRY *pgrfentry;
    bool FIsEntry() const { return (grf & 1) == 0; }
};
static inline u32 GrfFromLo(LO *plo)
{
    GRFSW sw;
    sw.grf = plo->grfSw;
    if (sw.FIsEntry())
        return sw.pgrfentry->grf;
    return sw.grf;
}
static inline void SetGrf(LO *plo, u32 grfSet)
{
    GRFSW sw;
    sw.grf = plo->grfSw;
    if (sw.FIsEntry())
        sw.pgrfentry->grf |= grfSet;
    else
        plo->grfSw = sw.grf | grfSet;
}
static inline void ClearGrf(LO *plo, u32 grfClear)
{
    GRFSW sw;
    sw.grf = plo->grfSw;
    if (sw.FIsEntry())
        sw.pgrfentry->grf &= ~grfClear;
    else
        plo->grfSw = sw.grf & ~grfClear;
}
extern "C" void func_001F3B28(SO *pso, int fRender)
{
    u32 grf = GrfFromLo(pso);
    if (fRender) {
        if (!(grf & 8)) {
            SetGrf(pso, 8);
            if ((pso->grfso & 0x800000000UL) && FIsLoInWorld(pso))
                AddAloToRenderTree(pso);
        }
    } else if (grf & 8) {
        ClearGrf(pso, 8);
        RemoveAloFromRenderTree(pso);
    }
}
