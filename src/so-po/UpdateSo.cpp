#include "clock.h"
#include "sly2.h"
#include "phys.h"
#include "so.h"
extern "C" {
struct LO;
void UpdateLo(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
struct PATHZONE;
PATHZONE *PpathzoneFindPos(QW pos, s32 fAllowDefault);
struct PATHZONE;
void SetSoPathzone(SO *so, PATHZONE *region);
}
extern "C" void UpdateSo(SO *pso)
{
    UpdateLo(pso);
    void *link = 0;
    if (pso->pphys)
        link = pso->pphys->plink;
    if (link) {
        SetSoPathzone(pso, PpathzoneFindPos(PosLoWorld(pso), 1));
    }
    if (pso->duFade != 0.0f) {
        pso->uFade += g_2dded0.dt * pso->duFade;
        if (pso->uFade <= 0.0f) {
            pso->uFade = 0.0f;
            pso->duFade = 0.0f;
            pso->Remove();
        } else if (pso->uFade >= 1.0f) {
            pso->uFade = 1.0f;
            pso->duFade = 0.0f;
        }
    }
}
