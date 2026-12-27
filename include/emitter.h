/* SPDX-License-Identifier: GPL-3.0-or-later */
/* EMITTER and its emit block EMITB (retail's name, from CopyEffectOwnerMargin). An EMITTER keeps a pointer to a shared,
   copy-on-write EMITB at 0xE4 (PemitbEnsureEmitter copies it when its reference count is 2 or more; OnEmitterValuesChanged hands the
   same word to SetRipgEmitb and SetBlipgEmitb). The *Emitter* functions of src/new_258658/ and their twins in src/suv-end/ read the
   EMITTER and its block; the RIP callbacks of src/rip/ (SetRipgEmitb, CopyEffectSourceIds, CopyFallingEffectImpactShape, PostRemitEmit) receive the block
   itself. Fields come from the matched functions that read them at those offsets. C and C++. */
#ifndef SLY2_EMITTER_H
#define SLY2_EMITTER_H
#include "types.h"
#include "sly2.h"
#include "lm.h"
#include "clq.h"

struct LO;
struct EMITMESH;
struct XFR;

/* EMITB::emitpk, the parameter block in use */
#define EMITPK_NONE (-1)
#define EMITPK_BLIP 0
#define EMITPK_RIP 1

/* EMITB::emitok, where particles start */
#define EMITOK_POINT 0
#define EMITOK_BOX 1
#define EMITOK_CURVE 2
#define EMITOK_MESH 3

/* EMITDV, the transform acceleration embedded in a BLIPG (BuildVelocityStepMatrix). */
struct EMITDV {
    /* 0x00 */ f32 acc[3];
    /* 0x0C */ f32 unknown_0xC;
    /* 0x10 */ QW axis;
    /* 0x20 */ f32 swCurl;
    /* 0x24 */ f32 damp;
};

/* One parameter block of an EMITB, 16-byte aligned: a kind word, then the payload at +0x30 (the func_002596F8 family returns
   &payload when the kind matches). */
struct EMITPARAMS {
    /* 0x00 */ s32 kind;
    union {
        /* 0x4 */ s32 blipmk;   /* EMITB 0xC4, the blip kind: EmitParticles (2: the spline sink) */
        s32 ripgt;               /* EMITB 0xC4, the rip kind: EmitRips (the group's type) */
    };
    /* 0x8 */ s32 oidA;         /* EMITB 0xC8: PostSuvLoad (SUV slot 15) and BindEmitter (emitpk 1): the object ids of a kind-1 block */
    union {
        /* 0xC */ s32 oidB;     /* EMITB 0xCC: PostSuvLoad, BindEmitter (emitpk 1) */
        s32 colorRanges;        /* EMITB 0xCC, the blip kind: LoadEmitblipColors and LoadEmitblipColorsFromBrx store the number of colour ranges */
    };
    /* 0x10 */ s32 oidC;        /* EMITB 0xD0: PostSuvLoad, BindEmitter */
    union {
        f32 field_0x14;         /* EMITB 0xD4: SetRipgEmitb copies it to the group */
        s32 oidSpline;          /* EMITB 0xD4: PostSuvLoad and BindEmitter (emitpk 0), for a kind-0 block */
    };
    /* 0x18 */ f32 gMin;        /* EMITB 0xD8, the rip kind: EmitRips (the particle scale range), FireExplsExplso (gD8, set from EXPLSO::g) */
    union {
        /* 0x1C */ s32 *table;  /* EMITB 0xDC, the blip kind: LoadEmitblipColors and LoadEmitblipColorsFromBrx allocate it (a count word, then the colours) */
        f32 gMax;                /* EMITB 0xDC, the rip kind: EmitRips, FireExplsExplso (gDC) */
    };
    union {
        struct CLQ clqSize;     /* EMITB 0xE0, the blip kind: SetBlipgEmitb prescales it */
    /* 0x20 */ struct VECTOR vecScale; /* EMITB 0xE0: FireExplsExplso scales it for a blip-kind block (EmitRips reads the rip kind's words at 0x24
                                          and 0x28 through EMITB::emitrip) */
    };
    union {
        /* EMITB 0xF0: CopyEffectSourceIds and PostRemitEmit read its first word. */
        s32 payload;
        f32 payloadFloat; /* SetBlipgEmitb reads the word as a float. */
    };
    union {
        /* EMITB 0xF4: PostRemitEmit and EmitBlips read the word. */
        f32 field_0x34;
        s32 field_0x34Word;
    };
    union {
        /* EMITB 0xF8 and 0xFC: EmitBlips draws the particle angle from this range. */
        struct { f32 min; f32 max; } blipAngle;
        u8 unknown_0x38[0x8];
    };
} __attribute__((aligned(16)));

/* 0x70 bytes, copied as one block by InitSpawnRecord and EmitRipsSphere. The named view comes first: a brace initialiser fills the first
   member (WakeSoWater), and each union here is one g++ marks with a CLOBBER there, which keeps retail's order of the stores. */
struct EMITV {
    /* 0x00 */ struct LM lmSpeed; /* ChooseEmitvVelocityAge passes it to ChooseEmitVelocity */
    /* 0x08 */ f32 field_0x08; /* SetBlipgEmitb tests this alongside field_0x30. */
    /* 0x0C */ f32 speed; /* ChooseEmitvVelocityAge passes this to ChooseEmitVelocity. */
    /* 0x10 */ QW direction;
    /* 0x20 */ QW axis; /* BuildVelocityStepMatrix's record takes its unit vector (SetEmitdvEmitb) */
    /* 0x30 */ f32 field_0x30;
    /* 0x34 */ s32 cParticlePerRing; /* OriginateParticles passes it to CalculateEmitvx */
    /* 0x38 */ f32 spread; /* ChooseEmitvVelocityAge passes this to ChooseEmitVelocity. */
    /* 0x3C */ f32 duration; /* SetBlipgEmitb uses this to scale the curves. */
    /* 0x40 */ struct LM lmTilt; /* OriginateParticles passes it to CalculateEmitvx: angles, pi/8 to pi/3 in WakeSoWater */
    /* 0x48 */ struct LM skip; /* ChooseEmitvVelocityAge samples this range. */
    /* 0x50 */ struct LM birth; /* ChooseEmitvVelocityAge samples this range. */
    u8 unknown_0x58[8];
    union {
        /* 0x60 */ struct CLQ clqRate; /* the blip kind: SetBlipgEmitb prescales it. */
        QW vecRip; /* the rip kind: EmitRips copies it to RIP 0x30, the ripple's scale curve */
    };
};
/* 0x40 bytes: EMITB 0xC0, the params block of the rip kind (EMITPARAMS has the blip kind's readings of the same words) */
struct EMITRIP {
    /* 0x00 */ s32 ript;        /* EmitRips (the RIP's type), SetEmitterRipt */
    /* 0x04 */ s32 ripgt;       /* EmitRips (the group's type) */
    /* 0x08 */ s32 oidA;        /* BindEmitter: the object ids EMITBINFO's pointers are looked up from */
    /* 0x0C */ s32 oidB;
    /* 0x10 */ s32 oidC;
    /* 0x14 */ f32 field_0x14;  /* SetRipgEmitb copies it to the group */
    /* 0x18 */ struct LM lmScale; /* EmitRips: the particle scale range */
    /* 0x20 */ f32 field_0x20;
    /* 0x24 */ f32 field_0x24;  /* EmitRips copies it and the next to RIP 0x24 and 0x28 */
    /* 0x28 */ f32 field_0x28;
    u8 unknown_0x2C[0x4];
    /* 0x30 */ f32 radiusBounce; /* PostShrapnelEmit copies these three to the spinning effect (SHRAPNEL) */
    /* 0x34 */ f32 restitution;
    /* 0x38 */ f32 friction;
    u8 unknown_0x3C[0x4];
} __attribute__((aligned(16)));
struct EMITBBOX { f32 minX, minY, minZ, minW, maxX, maxY, maxZ, maxW; };

/* an object a kind-2 EMITB follows: its +0xF4 points at a position */
struct EMITOBJ {
    u8 unknown_0x0[0xF4];
    /* 0xF4 */ QW *ppos;        /* FireExplsExplso (emitk 2) */
};

/* what EMITB::pinfo points at (0x14 bytes: StartEffectSpawner and FireExplsExplso copy them) */
struct EMITBINFO {
    /* 0x0 */ struct LO *plo;   /* PostRemitEmit: the object it looks its target up from; StartEffectSpawner (tests and clears it), UpdateEmitter (the owner), ModifyEmitterParticles, FireExplsExplso (EXPLSO::palo), ReparentEffectSpawnerToSource */
    /* 0x4 */ struct EMITOBJ *pobj; /* FireExplsExplso (emitk 2), UpdateEmitter (tests it before taking the emitter as the owner; guess) */
    /* 0x8 */ struct ALO *palo; /* EmitRips copies it into the particle (RIP::palo); a spline sink keeps its emitter here (OriginateSplineSinkParticles) */
    /* 0xC */ s32 field_0xC;    /* CopyEffectSourceIds, CopyFallingEffectImpactShape */
    /* 0x10 */ s32 field_0x10;  /* EmitRips (passed to the particle's Init), FireExplsExplso (EXPLSO::field_0x30 goes here) */
};

/* what an emitter hands EmitParticles: where to keep the groups it creates (UpdateEmitter, FireExplsExplso, EmitRips, EmitRipsSphere) */
struct EMITG {
    /* 0x0 */ struct BLIPG **ppblipg;
    /* 0x4 */ struct RIPG **ppripg;
    /* 0x8 */ struct LO *plo;
};

/* the emit block: 0x100 bytes, copy-on-write when cref >= 2 (PemitbEnsureEmitter, func_002590F0) */
struct EMITB {
    /* 0x00 */ s32 cref;                /* PemitbEnsureEmitter, func_002590F0 */
    /* 0x04 */ s32 emitpk;              /* which parameter block is in use (0 blip, 1 rip): PemitripEnsureEmitter, PemitblipEnsureEmitter, EmitParticles, UpdateEmitter, ModifyEmitterParticles */
    /* 0x08 */ struct EMITBINFO *pinfo; /* CopyEffectSourceIds, CopyFallingEffectImpactShape, PostRemitEmit; StartEffectSpawner (copies it, 0x14 bytes), UpdateEmitter, ModifyEmitterParticles */
    u8 unknown_0xC[0x4];
    /* 0x10 */ s32 emitok;              /* SetEmitterEmitok; StartEffectSpawner (1: a box), FireExplsExplso (emitk, 0..3: the position kind) */
    /* 0x14 */ s32 emitnk;              /* ChooseSpawnPosition: where a particle's normal comes from */
    /* 0x18 */ s32 emitvk;              /* how the particles take the velocity of the object they follow: 3 not at all, 2 its rotation only, 1 about their
                                           own position, else about the object's: ConvertEmitoPosVec (EMITO::sub.kind), OriginateSplineSinkParticles (a guess) */
    /* 0x1C */ struct XFR *pxfr;        /* FireExplsExplso (EXPLSO::pxfr goes here; the position is rotated by it) */
    /* 0x20 */ s32 oidReference;        /* PostSuvLoad (SUV slot 15), BindEmitter: the object the emitter follows (the first entry of pinfo's pointers); StartEffectSpawner */
    u8 unknown_0x24[0xC];
    union {
        /* 0x30 */ sptr field_0x30;      /* SetEmitterEmitok writes it, func_00258B00 and func_00259598 read it */
        s32 oidCurve;                    /* BindEmitter: the curve, looked up when emitok is 2 */
        struct EMITMESH *pemitmesh;      /* LoadEmitterFromBrx hands it to LoadEmitmeshFromBrx when emitok is 3 */
        struct EMITBBOX *pbox;           /* StartEffectSpawner (emitok 1) */
        QW pos;                          /* FireExplsExplso (emitok 0), EmitRipsSphere */
        QW *apos;                        /* FireExplsExplso (emitok 1 and 3: an array of positions) */
        char *pb;                        /* FireExplsExplso */
    };
    /* 0x40 */ QW vec;                  /* FireExplsExplso (EXPLSO::vec), EmitRipsSphere */
    union {
        /* 0x50 */ struct EMITV emitv;  /* InitSpawnRecord and EmitRipsSphere copy it as a block */
        struct { f32 gMin, gMax; } lmSpeed; /* FireExplsExplso: the speed range, scaled by EXPLSO::g */
    };
    union {
        /* 0xC0 */ struct EMITPARAMS params;
        struct EMITRIP emitrip;          /* EmitRipsSphere copies the block */
    };
};

#ifdef __cplusplus
#include "xfm.h"
#include "dl.h"
#include "bytes8.h"
struct RIPG;
struct BLIPG;

/* an emitter: an XFM (0xE0 bytes) with its own words from 0xE0. Readers are the functions of src/dzg-emitter/InitEmitb_file.cpp
   (several agree on each offset; StartEffectSpawner is the class's slot 15). */
struct EMITTER : XFM {
    /* 0xE0 */ s32 ensured;             /* PemitbEnsureEmitter; OnEmitterValuesChanged clears it, SetEmitterEnabled and SetEffectSpawnerTriggered set it, UpdateEmitter tests it */
    /* 0xE4 */ struct EMITB *pemitb;    /* PemitbEnsureEmitter, OnEmitterValuesChanged and the getters; StartEffectSpawner, UpdateEmitter, ModifyEmitterParticles */
    u8 unknown_0xE8[0x8];
    /* 0xF0 */ s32 emitk;               /* the emission mode (-1 unset, 0..3): StartEffectSpawner, UpdateEmitter, OnEmitterValuesChanged, SetEmitterEnabled, FPausedEmitter, InitEmitter */
    /* 0xF4 */ s32 cParticlesLeft;      /* -1 unlimited: UpdateEmitter; SetEmitterEnabled stores the enabled count, FPausedEmitter, StartEffectSpawner, InitEmitter */
    union {
        BYTES8 bytesRate;                /* StartEffectSpawner copies the pair as eight bytes */
        struct { f32 gMin, gMax; } lmRate; /* the range of rate: OnEmitterValuesChanged, UpdateEmitter, StartEffectSpawner, InitEmitter (both 10.0) */
    };
    /* 0x100 */ s32 field_0x100;        /* StartEffectSpawner (the class's slot 15, a method; nonzero: scales the density by the box) */
    /* 0x104 */ f32 uPause;             /* the chance to pause: UpdateEmitter, StartEffectSpawner */
    union {
        BYTES8 bytesPause;               /* StartEffectSpawner copies the pair as eight bytes */
        struct { f32 gMin, gMax; } lmPause; /* the pause time range: UpdateEmitter, StartEffectSpawner */
    };
    /* 0x110 */ f32 cMax;               /* UpdateEmitter (mode 1), StartEffectSpawner (nonzero picks mode 1) */
    /* 0x114 */ s32 fPauseIndefinite;   /* UpdateEmitter, StartEffectSpawner */
    /* 0x118 */ s32 oidTarget;          /* the object id of the second emitter (-1 none): StartEffectSpawner, UpdateEmitter, InitEmitter */
    /* 0x11C */ struct DL dlSrc;        /* the source list, ibDle 0x128: InitEmitter (InitDl), UpdateEmitter, StartEffectSpawner (AppendDlEntry) */
    /* 0x128 */ struct DLE dleSrc;      /* the entry in another emitter's dlSrc: StartEffectSpawner (AppendDlEntry), DrawBlipg walks it */
    /* 0x130 */ f32 rate;               /* OnEmitterValuesChanged, UpdateEmitter, StartEffectSpawner */
    /* 0x134 */ f32 dtReset;            /* UpdateEmitter, StartEffectSpawner (sets 1.0) */
    /* 0x138 */ f32 tReset;             /* UpdateEmitter, StartEffectSpawner */
    /* 0x13C */ f32 svRate;             /* UpdateEmitter, StartEffectSpawner */
    /* 0x140 */ f32 sRadius;            /* ModifyEmitterParticles, StartEffectSpawner */
    /* 0x144 */ f32 fracParticles;      /* UpdateEmitter */
    /* 0x148 */ f32 tUnpause;           /* PauseEmitter, PauseEmitterIndefinite, UnpauseEmitter, FPausedEmitter, InitEmitter */
    /* 0x14C */ struct RIPG *pripg;     /* the ripple group the emitter feeds: UpdateEmitter, OnEmitterValuesChanged, ReleaseEndedSpawnerOwners */
    /* 0x150 */ struct BLIPG *pblipg;   /* the blip group: UpdateEmitter, OnEmitterValuesChanged, ReleaseEndedSpawnerOwners, ModifyEmitterParticles */
};
#else
struct EMITTER {
    u8 unknown_0x0[0xE0];
    /* 0xE0 */ s32 ensured;             /* PemitbEnsureEmitter; OnEmitterValuesChanged clears it */
    /* 0xE4 */ struct EMITB *pemitb;    /* PemitbEnsureEmitter, OnEmitterValuesChanged and the getters */
};
#endif

#if defined(__mips__)
typedef char check_EMITB_size[(sizeof(struct EMITB) == 0x100) ? 1 : -1];
typedef char check_EMITB_params[((unsigned int)&((struct EMITB *)0)->params == 0xC0) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void FillVelocityStep(EMITDV *velocityStep, EMITB *record);
}
#endif

#endif
