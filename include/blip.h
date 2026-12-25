/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The blip classes (BLIPG: a group of radar markers, 0x460 bytes, derived from LO: its vtable at 0x2CB5D8 holds LO's slots, AcquireParticleSystem
   calls slots 7, 11 and 15; BLIP: one marker, 0x10C0 bytes, the slot size of SW::slotheapBlip). Only the words matched functions read. C++ */
#ifndef SLY2_BLIP_H
#define SLY2_BLIP_H
#include "sw.h"
#include "emitter.h"
#include "clq.h"

struct BLIPG : LO {
    u8 unknown_0x50[0x90];
    /* 0xE0 */ LO *ploSource;   /* SubscribeBlipgObject: the subscribed object */
    u8 unknown_0xE4[0xC];
    /* 0xF0 */ QW center;       /* ProjectBlipgTransformAccel stores the average of the active bounds here */
    /* 0x100 */ f32 radius;     /* ProjectBlipgTransformAccel stores the computed group radius here */
    u8 unknown_0x104[0xC];
    /* 0x110 */ CLQ clqSize;    /* SetBlipgEmitb scales the emit block's size curve here. */
    u8 unknown_0x11C[4];
    /* 0x120 */ f32 radiusBase; /* ProjectBlipgTransformAccel adds it to the computed radius */
    u8 unknown_0x124[0xC];
    /* 0x130 */ CLQ clqRate;    /* SetBlipgEmitb scales the emit block's rate curve here. */
    u8 unknown_0x13C[4];
    /* 0x140 */ CLQ clqFrame;    /* SetBlipgEmitb: the shader frame over a particle's life, frames per second in g1 */
    u8 unknown_0x14C[4];
    /* 0x150 */ CLQ clqLife;     /* SetBlipgEmitb: 0, 1 / duration, 0 */
    u8 unknown_0x15C[4];
    /* 0x160 */ s32 mode;       /* PblipNew: a blip of a group in mode 2 gets sprite data */
    u8 unknown_0x164[0xC];
    /* 0x170 */ EMITDV emitdv;  /* ProjectBlipgTransformAccel passes it to BuildVelocityStepMatrix */
    /* 0x1A0 */ s32 cqwTexture; /* PropagateBlipgShader: the quadwords of the texture packets, a power of two up to 16; reader: PropagateBlipgShader (a BLIPG method, guess) */
    u8 unknown_0x1A4[0xC];
    /* 0x1B0 */ QW aqw[0x20];   /* PropagateBlipgShader fills one 16-byte packet per shader frame (duplicated up to cqwTexture) */
    /* 0x3B0 */ s32 hasColor;   /* PropagateBlipgShader: set once the colour is taken from the shader */
    union {
        /* 0x3B4 */ u8 color[4]; /* PropagateBlipgShader: half the shader's colour, rounded up */
        u8 colors[0x80]; /* SetBlipgEmitb writes one RGBA per colour range. */
    };
    /* 0x434 */ s32 fEven; /* EmitBlips clears the low bit of the random frame index */
    /* 0x438 */ void *pgifs;    /* PropagateBlipgShader: the shader's GIF packet template, picked by the shader's flag 1 */
    /* 0x43C */ s32 blipok;     /* ProjectBlipgTransformAccel passes the group permission to its worker */
    /* 0x440 */ f32 field_0x440; /* SetBlipgEmitb copies the payload for kind 1, or 1.0 otherwise. */
    /* 0x444 */ s32 cblipe;     /* ProjectBlipgTransformAccel decrements it by the number of removed particles */
    /* 0x448 */ DL dlBlips;     /* InitParticleSystem: InitDl with ibDle 0x1090; PblipNew appends, RemoveBlip, OnBlipgRemove */
    /* 0x454 */ DLE dle;        /* the entry in the frame's list of groups (B_002DEAF0, InitDl with ibDle 0x454) */
    u8 unknown_0x45C[0x4];
    virtual void Slot49(); /* 49: implementation at 0x22D750, signature unknown */
    virtual void Slot50(); /* 50: implementation at 0x231220, signature unknown */
    virtual void SubscribeObject(LO *plo); /* 51: SubscribeBlipgObject */
};

/* One particle buffer holds positions, velocities and the animation settings. */
struct BLIPROW {
    s32 frame;
    s32 row;
    f32 angle;
    f32 spin;
} __attribute__((aligned(16)));

struct BLIPBUF {
    VECTOR pos[0x2B];
    VECTOR vel[0x2B];
    BLIPROW row[0x2B];
    u8 unknown_0x810[0x30];
};

struct BLIPSPR {
    VECTOR vel;
    VECTOR pos;
};

struct BLIP {
    /* 0x000 */ BLIPBUF buffers[2];
    /* 0x1080 */ s32 iblipfLatest; /* ProjectBlipgTransformAccel reads and alternates the active particle buffer */
    /* 0x1084 */ s32 cblipe;       /* ProjectBlipgTransformAccel reads the count for the active buffer */
    /* 0x1088 */ void *psp;     /* PblipNew: sprite data from SW::slotheapBlipSp */
    /* 0x108C */ BLIPG *pblipg; /* PblipNew, RemoveBlip */
    /* 0x1090 */ DLE dle;       /* the entry in BLIPG::dlBlips */
    u8 unknown_0x1098[0x28];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(EMITDV, 0x30);
SLY2_OFFSET_CHECK(EMITDV, axis, 0x10);
SLY2_OFFSET_CHECK(EMITDV, swCurl, 0x20);
SLY2_SIZE_CHECK(BLIPG, 0x460);
SLY2_SIZE_CHECK(BLIP, 0x10C0);
SLY2_SIZE_CHECK(BLIPBUF, 0x840);
SLY2_OFFSET_CHECK(BLIPBUF, vel, 0x2B0);
SLY2_OFFSET_CHECK(BLIPBUF, row, 0x560);
SLY2_OFFSET_CHECK(BLIPG, fEven, 0x434);
SLY2_OFFSET_CHECK(BLIPG, mode, 0x160);
SLY2_OFFSET_CHECK(BLIPG, center, 0xF0);
SLY2_OFFSET_CHECK(BLIPG, radius, 0x100);
SLY2_OFFSET_CHECK(BLIPG, radiusBase, 0x120);
SLY2_OFFSET_CHECK(BLIPG, emitdv, 0x170);
SLY2_OFFSET_CHECK(BLIPG, blipok, 0x43C);
SLY2_OFFSET_CHECK(BLIPG, cblipe, 0x444);
SLY2_OFFSET_CHECK(BLIPG, dlBlips, 0x448);
SLY2_OFFSET_CHECK(BLIPG, dle, 0x454);
SLY2_OFFSET_CHECK(BLIP, iblipfLatest, 0x1080);
SLY2_OFFSET_CHECK(BLIP, cblipe, 0x1084);
SLY2_OFFSET_CHECK(BLIP, pblipg, 0x108C);
SLY2_OFFSET_CHECK(BLIP, dle, 0x1090);
#endif
#endif
