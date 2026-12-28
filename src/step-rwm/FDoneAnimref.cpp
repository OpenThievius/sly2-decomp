// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "sma.h"
extern "C" {
struct DIRANIM;
s32 FAsegaGone(ASEGA *asega);
int FSmaRetracted(SMA *);
struct JUMPER;
s32 FJumperDone(struct JUMPER *pjumper);
s32 FDirAnimStopped(DIRANIM *pdiranim);
}

int FDoneAnimref(ANIMREF *ref)
{
    int result;
    switch (ref->kind) {
    case 0:
        result = ref->pinst == 0 || FAsegaGone((ASEGA *)ref->pinst);
        break;
    case 1:
        result = ref->pinst == 0 || FSmaRetracted((SMA *)ref->pinst) || ((SMA *)ref->pinst)->pasega == 0;
        break;
    case 2:
        result = ref->pinst == 0 || FJumperDone((JUMPER *)ref->pinst);
        break;
    case 3:
        result = ref->pinst == 0 || FDirAnimStopped((DIRANIM *)ref->pinst);
        break;
    case -1:
    default:
        result = 1;
    }
    return result;
}
