#include "button.h"
#include "sly2.h"
#include "sw.h"

extern "C" {
struct RSMG;
int FAddRsmg__FP4RSMGiPii3OIDN24(void *unused, RSMG *arsmg, int crsmgMax, int *pcrsmg, int fOnTrigger, int oidRoot, int oidSM, int oidGoal);
extern SW g_sw;
}

void SetAlarmRsmg__FP5ALARMi3OIDN22(BTN *pbtn, int fOnTrigger, int oidRoot, int oidSM, int oidGoal)
{
    FAddRsmg__FP4RSMGiPii3OIDN24(&g_sw, pbtn->arsmg, 8, &pbtn->crsmg, fOnTrigger, oidRoot, oidSM, oidGoal);
}
