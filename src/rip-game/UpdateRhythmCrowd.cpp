// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#define CHEER_LEVELS 3

enum OID { OID_NONE };
extern "C" {
int FSmaRetracted(SMA *);
struct SM;
struct ALO;
struct SMA;
void func_001F1448(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
int OidFromICheer(int);
}
void SetSmaGoal(SMA *, OID);

/* Has every crowd member cheer at the level the smoothed score reaches; one whose animation machine was retracted is let go. */
extern "C" void UpdateRhythmCrowd(RHYTHM *rhythm)
{
    for (int index = 0; index < rhythm->ccrowd; index++) {
        RHYTHMCROWD *member = &rhythm->acrowd[index];
        if (!member->link) continue;
        if (FSmaRetracted(member->link)) {
            func_001F1448(0, 0, -1, 0, &member->link);
            member->level = -1;
        } else {
            for (int level = 0; level < CHEER_LEVELS; level++) {
                if (member->threshold[level] <= rhythm->smooth) {
                    SetSmaGoal(member->link, (OID)OidFromICheer(level));
                    member->level = level;
                    break;
                }
            }
        }
    }
}
