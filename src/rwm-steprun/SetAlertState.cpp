#include "types.h"
#include "clock.h"
#include "guard.h"
extern "C" void SetAlertState(ALERT *palert, int nState);
void SetAlertState(ALERT *palert, int nState)
{
    float tNow = g_2dded0.t;
    palert->field_0x8 = nState;
    palert->tState = tNow;
}
