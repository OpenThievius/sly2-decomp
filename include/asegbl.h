/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ASEGBL, a blend aseg: an ASEG (asega.h) that mixes the weighted asegs of its entries. EnsureAsegBlendDynamic makes one from an array of entries
   (each cbBl bytes: an ASEGBLENTRY, then the caller's own fields, among them the entry's MRSG tables), ReblendAsegbl recomputes its length and
   tables when the weights change (blend/FillBlAmrsg_file.cpp). Its channels are driven by blend curves, one kind per kind of curve
   (animcurves.h): each asks the curves of the entries and adds them up by weight. C++ only. */
#ifndef SLY2_ASEGBL_H
#define SLY2_ASEGBL_H
#include "asega.h"
#include "sly2.h"

/* one entry: its weight and the aseg it plays (0 for none). The entries stand cbBl bytes apart */
struct ASEGBLENTRY {
    /* 0x0 */ f32 w;
    /* 0x4 */ ASEG *paseg;
};

/* one step of a section (the time between two labels): where it starts and how long it lasts, in the aseg's own time (FillBlAmrsg) */
struct MRSG {
    /* 0x0 */ f32 gStart;
    /* 0x4 */ f32 gLength;
};

/* one section of the blend: where each entry keeps its MRSGs, how many there are, and the blended ones */
struct MRSGC {
    /* 0x0 */ s32 ibMrsg;
    /* 0x4 */ s32 cmrsg;
    /* 0x8 */ MRSG *amrsg;
};

struct ASEGBL : ASEG {
    u8 unknown_0xB8[0x8];
    /* 0xC0 */ s32 cbBl;          /* CalculateBlendAmrsg, ReblendAsegbl, EvaluateAcgbl: the entry stride */
    /* 0xC4 */ s32 cbl;           /* the entry count */
    /* 0xC8 */ char *abl;         /* the entries */
    /* 0xCC */ s32 cmrsgc;        /* ReblendAsegbl */
    /* 0xD0 */ MRSGC *pamrsgc;    /* ReblendAsegbl */
    /* 0xD4 */ s32 dominant;      /* SetAsegblIpasegDominant: the entry that has all the weight, else -1 */
    /* 0xD8 */ ASEG *pasegEvents; /* ReblendAsegbl: the entry the events come from */
};

/* the curve of a blended channel: apanim holds the entries' curves (0 where an entry does not drive the channel, which then rests) */
struct BLENDANIM : ASEGANIM {
    /* 0x4 */ ASEGBL *pasegbl;
    /* 0x8 */ MRSGC *pmrsgc;      /* the section it is timed by; 0 for the whole aseg */
    /* 0xC */ ASEGANIM **apanim;
};

/* by kind of curve: rotation (EvaluateAcsb, kind 5 of PacrNew), position (EvaluateAcpbl, kind 2 of PacpNew) and scalar (EvaluateAcgbl) */
struct BLENDANIMR : BLENDANIM {
    /* 0x10 */ QW dofRest;
};
struct BLENDANIMP : BLENDANIM {
    /* 0x10 */ VECTOR posRest;
};
struct BLENDANIMG : BLENDANIM {
    /* 0x10 */ f32 gRest;
};

#if defined(__mips__)
SLY2_SIZE_CHECK(ASEG, 0xB8);
SLY2_OFFSET_CHECK(ASEGBL, cbBl, 0xC0);
SLY2_OFFSET_CHECK(ASEGBL, pasegEvents, 0xD8);
SLY2_OFFSET_CHECK(BLENDANIM, apanim, 0xC);
SLY2_OFFSET_CHECK(BLENDANIMG, gRest, 0x10);
#endif
#endif
