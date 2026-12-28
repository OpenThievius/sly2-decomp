// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
/* A candidate of the world's target list (SW::atgt, 0x30 bytes) as this function reads it: the object, the member of it, and how far it is.
   TGT names the first word as an object id and the second as the target's definition. */
struct TARGETVIEW { LO *plo; s32 imember; float dist; u8 unknown_0xC[0x30 - 0xC]; };
/* an object of class 0x26: the attach kind it asks for */
struct TARGETKINDVIEW : LO { u8 unknown_0x50[0xBC]; s32 kind; };
extern SW B_003DD490;
extern SLY *g_2e1e40; /* the player */
extern float D_FLT_002BF660; /* the farthest a candidate may be */
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
}
/* Attaches the player to the first candidate, within reach, whose class has an attach kind. */
extern "C" int FAttachGroundTarget(ATTACH *pattach, int arg1, int arg2)
{
    int ctarget = B_003DD490.ctgt;
    for (int itarget = 0; itarget < ctarget; itarget++) {
        TARGETVIEW *ptarget = (TARGETVIEW *)&B_003DD490.atgt[itarget];
        if (ptarget->dist > D_FLT_002BF660)
            break;
        LO *plo = ptarget->plo;
        int kind;
        if (FIsBasicDerivedFrom(plo, 0x13) || FIsBasicDerivedFrom(plo, 0xB)) {
            kind = pattach->pjt == g_2e1e40 ? 6 : 5;
        } else if (FIsBasicDerivedFrom(plo, 0x1B)) {
            kind = 8;
        } else if (FIsBasicDerivedFrom(plo, 0xC) || FIsBasicDerivedFrom(plo, 0x22)) {
            kind = 0;
        } else if (FIsBasicDerivedFrom(plo, 0x26)) {
            kind = ((TARGETKINDVIEW *)ptarget->plo)->kind;
        } else if (FIsBasicDerivedFrom(plo, 0x23)) {
            kind = 7;
        } else {
            kind = -1;
        }
        if (kind != -1) {
            StartAttach(pattach, kind, plo, ptarget->imember);
            return 1;
        }
    }
    return 0;
}
