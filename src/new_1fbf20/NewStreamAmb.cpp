// SPDX-License-Identifier: GPL-3.0-or-later
#include "streamamb.h"
extern "C" {
STREAMAMB *InitStreamAmb(STREAMAMB *pamb, s32 record, s32 start);
void *PvAllocStreamAmb(s32 cb);

STREAMAMB *NewStreamAmb(s32 record, s32 start) {
    STREAMAMB *pamb;
    if (record != 0)
        pamb = InitStreamAmb((STREAMAMB *)PvAllocStreamAmb(sizeof(STREAMAMB)), record, start);
    else
        pamb = 0;
    return pamb;
}

}
