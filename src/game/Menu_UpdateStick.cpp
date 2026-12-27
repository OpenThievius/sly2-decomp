// SPDX-License-Identifier: GPL-3.0-or-later
#include "joy.h"
#include "menu.h"
extern "C" float atan2f(float, float);
extern "C" void Menu_UpdateStick(MENU *pthis)
{
    JOY *psrc = pthis->pjoy;
    if (psrc == 0)
        return;
    int stickIndex = pthis->direction;
    if (stickIndex == -1) {
        if (psrc->uStickLeft > 0.8f) {
            float angle = atan2f(psrc->yStick, psrc->xStick);
            float scaled = angle * 1.27323949f + 8.5f;
            int target = (int)scaled;
            int wrapped = (stickIndex < target) ? target : target + 7;
            int remainder = target - ((wrapped >> 3) << 3);
            pthis->Slot14(remainder);
        }
    } else {
        if (psrc->uStickLeft < 0.5f)
            pthis->Slot14(-1);
    }
}
