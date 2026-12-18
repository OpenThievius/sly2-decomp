// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" void *memmove(void *, const void *, unsigned);
#include "dl.h"
struct JSGE;
struct TN;
struct SEQNODE : BASIC {
    /* 0x10 */ s32 cref;      /* the reference count: Seqnode_AddRef adds one, Seqnode_Release frees the node when it reaches 0 */
    LO *psw;        /* 0x14 */
    LO *ploCtx;     /* 0x18 */
    LO *plo1C;      /* 0x1C */
    LO *plo20;      /* 0x20 */
    LO *psubject;   /* 0x24 */
    JSGE *precFirst; /* 0x28 */
    JSGE *precLast;  /* 0x2C */
    JSGE *precCur;   /* 0x30 */
    float rClock;   /* 0x34 */
    int fHandsOff;  /* 0x38 */
    int grfHandsOff;/* 0x3C */
    JSGE *precDrive; /* 0x40 */
    LO *ploDrive;   /* 0x44 */
    int fVjoyHold;  /* 0x48 */
    LO *pasega;     /* 0x4C */
    LO *pjsg;       /* 0x50 */
    LO *pjtPose;    /* 0x54 */
    LO *psma;       /* 0x58 */
    int fSmaCur;    /* 0x5C */
    LO *ploShown;   /* 0x60 */
    LO *ploSw;      /* 0x64 */
    JSGE *precStream;/* 0x68 */
    TN *ptn;        /* 0x6C */
    int fTnAdded;   /* 0x70 */
    LO *ploLook;    /* 0x74 */
    float sCrv78;   /* 0x78 */
    float sCrv7C;   /* 0x7C */
    float tCam;     /* 0x80 */
    /* 0x84 to 0x9B: the camera move's data, whose address is the camera policy's argument (StopSeqnodeCameraMove passes it to
       RevokeCmPolicy; StartSeqnodeCameraMove, 0x1E57A0, still assembly, fills it and passes it to SetCmPolicy) */
    /* 0x84 */ void *apvCamPose[2]; /* reader: StartSeqnodeCameraMove stores the two pose blocks of its source records (+0x10) */
    /* 0x8C */ float dtCamMove; /* reader: StartSeqnodeCameraMove stores its time argument */
    int field_0x90; /* StopSeqnodeCameraMove stores its argument; StartSeqnodeCameraMove sets 1 */
    /* 0x94 */ int field_0x94; /* reader: StartSeqnodeCameraMove copies the first source's word at +0x44 */
    /* 0x98 */ SEQNODE *pseqnodeCam; /* reader: StartSeqnodeCameraMove stores the node itself */
    int fCamMove;   /* 0x9C */
    LO *pjtBinoc;   /* 0xA0 */
    int cattach;    /* 0xA4 */
    LO *aploAttach[4]; /* 0xA8 */
    int an1Attach[4];  /* 0xB8 */
    int an2Attach[4];  /* 0xC8 */
    LO *ploD8;      /* 0xD8 */
    LO *ploDC;      /* 0xDC */
    int fE0;        /* 0xE0 */
    /* 0xE4 */ DLE dleJsg; /* its entry in the owning JSG's dlSeqnode: InitJsg sets that list's ibDle to 0xE4, PseqnodeFind follows next */
    void *pamb;     /* 0xEC */
};
extern "C" void DetachSeqnodeObject(SEQNODE *pseqnode, LO *plo, int n1, int n2)
{
    if (FIsBasicDerivedFrom(plo, 0x33) != 0) {
        int cattach = pseqnode->cattach;
        int iattach;
        for (iattach = 0; iattach < cattach; iattach++) {
            if (pseqnode->aploAttach[iattach] == plo)
                break;
        }
        if (iattach < cattach) {
            memmove(&pseqnode->aploAttach[iattach], &pseqnode->aploAttach[iattach + 1], (cattach - iattach) * 4 - 4);
            pseqnode->cattach--;
            ((STEP *)plo)->ReleaseSmKinds(n1, n2);
        }
    }
}
