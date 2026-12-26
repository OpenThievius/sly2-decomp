/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "streamamb.h"
extern "C" void SetAmbGrf(AMB *, int, int);
extern "C" void SetAmbSlotPan(STREAMAMB *amb, unsigned slot, int degrees)
{
    if (slot < 6) {
        int pan = degrees % 360;
        if (pan < 0)
            pan += 360;
        if (pan != amb->slotPan[slot]) {
            amb->mask |= 1 << slot;
            amb->slotPan[slot] = pan;
            SetAmbGrf(amb, 0x100, 0x100);
        }
    }
}
