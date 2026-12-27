#include "joy.h"
#include "clock.h"

extern "C" void UpdateVjoyPressTimes(JOY *vjoy)
{
    s32 buttonsOld = vjoy->field_0x78;
    s32 buttonsNew = vjoy->grfbtn;
    float timeNow = g_2dded0.t;
    s32 buttonsPressed = buttonsNew & ~buttonsOld;
    vjoy->field_0x78 = buttonsNew;
    if (buttonsPressed != 0) {
        float *ptButton = vjoy->tButton;
        do {
            if (buttonsPressed & 1)
                *ptButton = timeNow;
            buttonsPressed >>= 1;
            ptButton++;
        } while (buttonsPressed != 0);
    }
    vjoy->tStickLeft[vjoy->uStick > 0.0f] = timeNow;
    vjoy->tStickRight[vjoy->field_0x2C > 0.0f] = timeNow;
}
