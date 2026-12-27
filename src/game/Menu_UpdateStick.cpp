// SPDX-License-Identifier: GPL-3.0-or-later
#include "joy.h"
#include "menu.h"
#define DIRECTION_COUNT 8
#define SECTORS_PER_RADIAN 1.27323949f
extern "C" float atan2f(float, float);
extern "C" void Menu_UpdateStick(MENU *pthis)
{
    JOY *joy = pthis->pjoy;
    if (joy == 0)
        return;
    if (pthis->direction == -1) {
        if (joy->uStickLeft > 0.8f) {
            float angle = atan2f(joy->yStick, joy->xStick);
            int sector = (int)(angle * SECTORS_PER_RADIAN + 8.5f);
            pthis->Slot14(sector % DIRECTION_COUNT);
        }
    } else {
        if (joy->uStickLeft < 0.5f)
            pthis->Slot14(-1);
    }
}
