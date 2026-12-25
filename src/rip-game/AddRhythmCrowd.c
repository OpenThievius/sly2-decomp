// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

#define CROWD_MAX 0x80

/* a C view of rhythm.h's RHYTHMCROWD and RHYTHM (C++ only): the names are the shared header's */
struct RHYTHMCROWD {
    s32 oid;
    s32 oidCheer;
    void *link;
    s32 level;
    f32 threshold[3];
};

struct RHYTHM {
    u8 unknown_0x0[0x2A8];
    u32 ccrowd;
    struct RHYTHMCROWD acrowd[CROWD_MAX];
};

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
