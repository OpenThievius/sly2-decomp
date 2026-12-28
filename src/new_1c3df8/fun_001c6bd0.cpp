#include "dprize.h"
#include "clock.h"
struct LO;
extern "C" void func_001A58D0(LO *plo, LO *ploParent, int grf);
extern "C" const char RO_002A2D00[];
extern "C" const float g_2a7758;
extern "C" void func_001C6BD0(DPRIZE *pdprize, QW pos, QW vel, float dtDelay, float dtLife)
{
    pdprize->Add();
    func_001A58D0(pdprize, 0, 0);
    pdprize->TranslateToPos(pos);
    pdprize->Slot30((void *)RO_002A2D00);
    VECTOR *pvLinear = (VECTOR *)&pdprize->pxfLinear->vel;
    pvLinear->z = 0;
    pvLinear->y = 0;
    pvLinear->x = 0;
    VECTOR *pvAngular = (VECTOR *)&pdprize->pxfAngular->vel;
    pvAngular->z = 0;
    pvAngular->y = 0;
    pvAngular->x = 0;
    pdprize->dtDelay = dtDelay;
    pdprize->landing = 0;
    pdprize->SetDprizes(DPRIZES_LAUNCHED);
    *(QW *)&pdprize->velocity = vel;
    float expire = g_2a7758;
    if (dtLife != g_2a7758)
        expire = g_2dded0.t + dtLife;
    pdprize->tExpire = expire;
}
