// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"

#define CROWD_MAX 0x80

/* Adds a member to the crowd: the object with id `oid`, cheering at first as `oidCheer`. BindRhythmCrowd finds the object. */
void AddRhythmCrowd(struct RHYTHM *rhythm, s32 oid, s32 oidCheer) {
    u32 crowdCount;
    struct RHYTHMCROWD *member;

    crowdCount = rhythm->ccrowd;
    if (crowdCount < CROWD_MAX) {
        rhythm->ccrowd = crowdCount + 1;
        member = &rhythm->acrowd[crowdCount];
        member->oid = oid;
        member->oidCheer = oidCheer;
        member->level = -1;
    }
}
