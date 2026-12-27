#include "joy.h"
extern "C" void ClearVjoyPresses(JOY *, int);
extern "C" void ResetVjoy(JOY *vjoy)
{
    vjoy->xLeft = vjoy->yLeft = vjoy->radStick = vjoy->uStick = 0.0f;
    vjoy->field_0x20 = vjoy->field_0x24 = vjoy->field_0x28 = vjoy->field_0x2C = 0.0f;
    vjoy->grfbtn = 0;
    ClearVjoyPresses(vjoy, 0xFFFF);
}
