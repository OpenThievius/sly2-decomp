/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The laser object and its beams (retail 0x1DEDB0 to 0x1DFAD8: LASER, BEAM, SEG, KEY). Names and meanings are ours, from what
   FindLaserEndpointFx, NotifyLaserXpEnded, ClipLaserBeams and AdvanceLaserBeams do with them: each of those sources used to declare its own
   view of the object, and two of them declared GetLaserBeamPoints with different types. Offsets are the ones all four agree on.
   A beam's contacts (MQ and SIDE here before) are the shared XP and XPD of include/xp.h.
   A LASER is an SO (0x150 bytes, UpdateSo and CSo_LoadFromBrx take it); its own fields start at 0x150. C++. */
#ifndef SLY2_LASER_H
#define SLY2_LASER_H
#include "types.h"
#include "so.h"
#include "oxa.h"
#include "xp.h"

struct KEY { float a, b, c, sDuration, t; };

/* How a beam's end moves along its path, as the level file gives it (BuildLaserBeams reads it before it overwrites it with the keys). */
struct SEGPATH {
    /* 0x0 */ f32 u;           /* where it starts, 0 to 1 */
    /* 0x4 */ f32 speed;       /* negative: it runs backward */
    /* 0x8 */ f32 period;      /* the time of one run; with it the speed is the length over it */
    /* 0xC */ s32 kind;        /* 8: start over at the end, 0: jump to the other end, 16: speed up, cruise, slow down and come back */
};

/* One animated segment of a beam (0xA0 bytes). */
struct SEG {
    /* 0x00 */ s32 oid;      /* BuildLaserBeams: the object that carries this end, -1 for the laser itself */
    /* 0x04 */ int nState;   /* AdvanceLaserBeams: 1 while it plays */
    u8 unknown_0x8[0x8];
    union {
        /* 0x10 */ QW pos;           /* nState 0: a point in the laser's space (BuildLaserBeams, GetLaserBeamPoints) */
        struct {
            /* 0x10 */ struct CRV *pcrv; /* nState 1: the path */
            /* 0x14 */ float s;
            union {
                /* 0x18 */ SEGPATH path; /* before BuildLaserBeams */
                struct {
                    /* 0x18 */ int ckey;
                    /* 0x1C */ KEY akey[6];
                    /* 0x94 */ int ikey;
                };
            };
        };
    };
};

struct BEAM {
    SEG aseg[2];       /* 0x000 */
    float sFull;       /* 0x140 */
    float sClipped;    /* 0x144 */
    XP *pxpFirst;      /* 0x148: the beam's contacts (XP, include/xp.h), linked through pxpNext */
    u8 unknown_0x14C[4];
};

struct ASEG;
struct ASEGA;
struct ASEGANIM;

/* The effect at one end of the beams: an object, the animation it plays and the curve that scales it (FindLaserEndpointFx, RenderLaserSelf) */
struct LASERFX {
    struct LO *plo;
    struct ASEG *paseg;
    struct ASEGA *pasega;
    struct ASEGANIM *panim;
};

struct LASER : SO {
    /* 0x150 */ s32 coid;       /* NLaserIgnoreIntersection: the objects by id it singles out, then those by class (AddLaserFilterCid adds one) */
    /* 0x154 */ s32 aoid[7];
    /* 0x170 */ s32 ccid;
    /* 0x174 */ s32 acid[7];
    u8 unknown_0x190[0x8];         /* NLaserIgnoreIntersection reads an oid and a class filter here (one reader, not a method: its own view) */
    /* 0x198 */ int cbeam;
    /* 0x19C */ BEAM *abeam;
    /* 0x1A0 */ LASERFX afx[2];
    /* 0x1C0 */ float dt;
};

#endif
