#include "joy.h"

extern "C" void ClearVjoyPresses(JOY *pjoy, int grfbtn)
{
    if (grfbtn != 0) {
        float *ptButton = pjoy->tButton;
        do {
            if (grfbtn & 1)
                *ptButton = -3.402823466e+38f;
            grfbtn >>= 1;
            ptButton++;
        } while (grfbtn != 0);
    }
}
