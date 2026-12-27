// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goalpost.h"
#include "sw.h"
#define FIND_NEAREST 4 /* PloFindSwObject: the match nearest the context object */
extern "C" {
extern SW B_003DD490;
struct STEPGUARD;
void PostGuardLoad(STEPGUARD *guard);
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void PostLoadGuardPosts(STEPGUARDPOSTS *pguard)
{
    int ipost = 0;
    PostGuardLoad(pguard);
    for (; ipost < pguard->cpost; ipost++) {
        POSTPAIR *ppost = &pguard->apost[ipost];
        ppost->ploA = PloFindSwObject_thunk(&B_003DD490, FIND_NEAREST, ppost->oidA, pguard);
        ppost->pvolumeA = PloFindSwObject_thunk(&B_003DD490, FIND_NEAREST, ppost->oidVolumeA, pguard);
        ppost->ploB = PloFindSwObject_thunk(&B_003DD490, FIND_NEAREST, ppost->oidB, pguard);
        ppost->pvolumeB = PloFindSwObject_thunk(&B_003DD490, FIND_NEAREST, ppost->oidVolumeB, pguard);
    }
}
}
