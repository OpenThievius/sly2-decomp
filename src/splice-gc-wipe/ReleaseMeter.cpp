#include "meter.h"

extern "C" void SetMeterState(METER *, unsigned);

extern "C" void ReleaseMeter(METER *meter)
{
    SetMeterState(meter, METERSTATE_Hidden);
    meter->pblot = 0;
}
