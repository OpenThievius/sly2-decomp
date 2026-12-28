/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SEQNODE, a node of a running sequence (JT::pseqnode while one drives the player): it runs the records from precFirst to precLast.
   Its slots 1 and 2 are Seqnode_AddRef and Seqnode_Release
   (src/stepguard-jsg/AddJsgContext_file.cpp). C++ only. */
#ifndef SLY2_SEQNODE_H
#define SLY2_SEQNODE_H
#include "lo.h"
#include "dl.h"
#include "jsge.h"

struct TN;

struct SEQNODE : BASIC {
    /* 0x10 */ s32 cref; /* the reference count: the node is freed when it reaches 0 */
    /* 0x14 */ LO *psw; /* the JSG that owns the node */
    /* 0x18 */ LO *ploCtx; /* the object that ids are searched from */
    /* 0x1C */ LO *plo1C;
    /* 0x20 */ LO *plo20; /* the actor the SetActor record names */
    /* 0x24 */ LO *psubject; /* the object the current record acts on */
    /* 0x28 */ JSGE *precFirst;
    /* 0x2C */ JSGE *precLast;
    /* 0x30 */ JSGE *precCur;
    /* 0x34 */ float rClock; /* the time the current record started */
    /* 0x38 */ int fHandsOff;
    /* 0x3C */ int grfHandsOff;
    /* 0x40 */ JSGE *precDrive; /* the record that drives the joystick of ploDrive */
    /* 0x44 */ LO *ploDrive;
    /* 0x48 */ int fVjoyHold;
    /* 0x4C */ LO *pasega;
    /* 0x50 */ LO *pjsg;
    /* 0x54 */ LO *pjtPose;
    /* 0x58 */ LO *psma;
    /* 0x5C */ int fSmaCur;
    /* 0x60 */ LO *ploShown;
    /* 0x64 */ LO *ploSw;
    /* 0x68 */ JSGE *precStream;
    /* 0x6C */ TN *ptn;
    /* 0x70 */ int fTnAdded;
    /* 0x74 */ LO *ploLook;
    /* 0x78 */ float sCrv78; /* the place of the MoveTo target on the curve the player is attached to */
    /* 0x7C */ float sCrv7C; /* the place of the Climb target on the pipe's curve */
    /* 0x80 */ float tCam; /* when the camera move ends */
    /* 0x84 to 0x9B: the camera move's data, the argument of the camera policy */
    /* 0x84 */ void *apvCamPose[2]; /* the positions of the two records the move goes between, and what follows them */
    /* 0x8C */ float dtCamMove;
    /* 0x90 */ int field_0x90; /* StopSeqnodeCameraMove stores its argument; StartSeqnodeCameraMove sets 1 */
    /* 0x94 */ int field_0x94; /* arg[13] of the first camera record */
    /* 0x98 */ SEQNODE *pseqnodeCam; /* the node itself */
    /* 0x9C */ int fCamMove;
    /* 0xA0 */ LO *pjtBinoc;
    /* 0xA4 */ int cattach;
    /* 0xA8 */ LO *aploAttach[4];
    /* 0xB8 */ int an1Attach[4];
    /* 0xC8 */ int an2Attach[4];
    /* 0xD8 */ LO *ploD8; /* the guard of a guard script that is waited for */
    /* 0xDC */ LO *ploDC; /* that script */
    /* 0xE0 */ int fSimpleWalk; /* copied into the walk goals a record starts */
    /* 0xE4 */ DLE dleJsg; /* its entry in the owning JSG's dlSeqnode */
    /* 0xEC */ void *pamb;
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(SEQNODE, cref, 0x10);
SLY2_OFFSET_CHECK(SEQNODE, precDrive, 0x40);
SLY2_OFFSET_CHECK(SEQNODE, dleJsg, 0xE4);
SLY2_OFFSET_CHECK(SEQNODE, pamb, 0xEC);
#endif
#endif
