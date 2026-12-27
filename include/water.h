/* SPDX-License-Identifier: GPL-3.0-or-later */
/* WATER, a body of water (FIsBasicDerivedFrom class of the object a player swims in, JT 0x108C): an SO subclass whose own fields start at
   0x150. Its functions are those of src/break-mat/InitBrk_file.cpp (UpdateWater, RemoveWater, HandleWaterMessage, UGetWaterSubmerged,
   AddSoWaterAcceleration); it drives the objects in it through XA records (xa.h). Two readers outside that file see the rest of the
   object: UpdateJtWater (ub-light/ub_light_1a2358.cpp) and SpawnSurfaceContactEffects (dzg-emitter/InitEmitb_file.cpp). C++ only. */
#ifndef SLY2_WATER_H
#define SLY2_WATER_H
#include "so.h"
#include "sly2.h"
#include "xa.h"
#include "expl.h"

struct WATER : SO {
    /* 0x150 */ XA *pxaFirst;      /* the objects in the water: UpdateWater, UpdateSwXaList, RemoveWater, HandleWaterMessage */
    u8 unknown_0x154[0xC];
    /* 0x160 */ VECTOR vecCurrent; /* LoadScaleMatrixVector: the velocity of the current, before the water's rotation */
    /* 0x170 */ EXPL *pexplEnter;  /* UpdateWater explodes it where an object falls in; none when null */
    /* 0x174 */ EXPL *pexplSplash; /* UpdateJtWater explodes it where a part of the player crosses the surface */
    /* 0x178 */ LO *ploDroplet;    /* SpawnSurfaceContactEffects: what a droplet looks like; no droplets without it */
    /* 0x17C */ LO *ploRipple;     /* the same: what a ripple looks like; no ripples without it */
    /* 0x180 */ s32 fSound;        /* the same: the playable objects in it make a wading sound */
    /* 0x184 */ s32 damage;        /* UpdateJtWater: what it does to a player in it (WKR::damage) */
    /* 0x188 */ s32 grftak;        /* the same: WKR::grftak */
};

/* the messages an object gets when it enters and leaves a water */
#define MSGID_WATER_ENTER 4
#define MSGID_WATER_LEAVE 5

/* what those messages carry to the object: UpdateWater, HandleWaterMessage */
struct WATERMSG {
    WATER *pwater;
    SO *pso;
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(WATER, vecCurrent, 0x160);
SLY2_OFFSET_CHECK(WATER, grftak, 0x188);
#endif
#endif
