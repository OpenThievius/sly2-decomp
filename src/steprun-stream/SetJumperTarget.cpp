// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "step.h"
#include "xf.h"

#include "lookat.h"

extern "C" {
QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
void SetJumperTarget(JUMPER *pjumper, QW pos) {
    switch (pjumper->state) {
    case 0:
        pjumper->posTarget = pos;
        break;
    case 1:
    case 2:
        if (pjumper->fTrackTarget != 0) {
            LOOKATGOAL *plookat = pjumper->plookat;
            plookat->posTarget = ConvertXfPos(0, pjumper->pso->pxfLinear->pxfParent, pos);
        }
        break;
    }
}
}
