// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "rhythm.h"
#define FIND_BENEATH 1
#define FIND_NEAREST 4
#define OID_CHEER_MACHINE 0x625
#define CHEER_LEVELS 3

extern "C" {
extern SW g_sw;
struct SM;
struct ALO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void ReplaceSma(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
int ICheerFromOid(int);
float GRandInRange(float, float);
}

/* Finds the objects of the crowd and starts their animation machines. The score's range is cut in three, each member's thresholds up to half
   a part off, so that the crowd does not change its cheer all at once. */
extern "C" void BindRhythmCrowd(RHYTHM *rhythm)
{
    float third = __builtin_fabsf(rhythm->lmScore.gMax - rhythm->lmScore.gMin) * 0.33333334f;
    float half = third * 0.5f;
    for (int index = 0; index < rhythm->ccrowd; index++) {
        RHYTHMCROWD *member = &rhythm->acrowd[index];
        LO *object = PloFindSwObject_thunk(&g_sw, FIND_NEAREST, member->oid, rhythm);
        if (!object) continue;
        void *machine = PloFindSwObject_thunk(&g_sw, FIND_BENEATH, OID_CHEER_MACHINE, object);
        if (!machine) continue;
        ReplaceSma((SM *)machine, (ALO *)object, member->oidCheer, 0, &member->link);
        member->level = ICheerFromOid(member->oidCheer);
        float threshold = rhythm->lmScore.gMax;
        for (int level = 0; level < CHEER_LEVELS - 1; level++) {
            threshold -= third;
            member->threshold[level] = GRandInRange(threshold - half, threshold + half);
        }
        member->threshold[CHEER_LEVELS - 1] = rhythm->lmScore.gMin;
    }
}
