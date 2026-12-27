#include "joy.h"

void ClearVjoyPresses(char *pvjoy, int grfbtn)
{
    if (grfbtn != 0) {
        float *ptButton = ((JOY *)pvjoy)->tButton;
        do {
            if (grfbtn & 1)
                *ptButton = -3.402823466e+38f;
            grfbtn >>= 1;
            ptButton++;
        } while (grfbtn != 0);
    }
}
