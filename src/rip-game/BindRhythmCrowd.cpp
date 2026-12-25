// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#define FIND_BENEATH 1
#define FIND_NEAREST 4
#define OID_CHEER_MACHINE 0x625
#define CHEER_LEVELS 3

extern "C" {
extern char B_003DD490;
void *PloFindSwObject_thunk(void *, int, int, void *);
void func_001F1448(void *, void *, int, int, SMA **);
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
        void *object = PloFindSwObject_thunk(&B_003DD490, FIND_NEAREST, member->oid, rhythm);
        if (!object) continue;
        void *machine = PloFindSwObject_thunk(&B_003DD490, FIND_BENEATH, OID_CHEER_MACHINE, object);
        if (!machine) continue;
        func_001F1448(machine, object, member->oidCheer, 0, &member->link);
        member->level = ICheerFromOid(member->oidCheer);
        float threshold = rhythm->lmScore.gMax;
        for (int level = 0; level < CHEER_LEVELS - 1; level++) {
            threshold -= third;
            member->threshold[level] = GRandInRange(threshold - half, threshold + half);
        }
        member->threshold[CHEER_LEVELS - 1] = rhythm->lmScore.gMin;
    }
}
