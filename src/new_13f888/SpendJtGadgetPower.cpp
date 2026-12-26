#include "jt.h"
#include "clock.h"
#include "shopmenu.h"
extern "C" {
int GetJtPower(JT *);
void SetJtPower(JT *, int);
extern GADGETDEF D_002BCD00[];
}

extern "C" void SpendJtGadgetPower(JT *jt, int gadget)
{
    if (gadget != -1)
        SetJtPower(jt, GetJtPower(jt) - D_002BCD00[gadget].power);
    jt->field_0x1304 = g_2dded0.t;
}
