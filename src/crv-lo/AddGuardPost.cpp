// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goalpost.h"
extern "C" void AddGuardPost(STEPGUARDPOSTS *pguard, int oidA, int oidVolumeA, int oidB, int oidVolumeB)
{
    int ipost = pguard->cpost;
    pguard->cpost = ipost + 1;
    POSTPAIR *ppost = &pguard->apost[ipost];
    ppost->oidA = oidA;
    ppost->oidVolumeA = oidVolumeA;
    ppost->oidB = oidB;
    ppost->oidVolumeB = oidVolumeB;
}
