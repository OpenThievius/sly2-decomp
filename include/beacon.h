/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BEACON, the marker over an object of the level: InitBeacon, UpdateBeacon and DrawBeacon (src/so-wr) agree on the layout. C++ only. */
#ifndef SLY2_BEACON_H
#define SLY2_BEACON_H
#include "alo.h"
#include "so.h"

struct JOB;

/* BEACON::kind: when it shows */
enum BeaconKind {
    BEACON_KIND_NO_JOB = 0,   // shown while no job runs
    BEACON_KIND_JOB = 1,      // shown while one does
    BEACON_KIND_ALL_CLUES = 2 // drawn while no job runs, every clue is found, its gadget is not acquired and its job's end task is done
};

struct BEACONTEXT {
    u8 unknown_0x0[0x6C];
    /* 0x6C */ s32 stringId;
};

struct BEACONSOURCE {
    u8 unknown_0x0[0x7C];
    /* 0x7C */ BEACONTEXT *text;
};

struct BEACON : SO {
    /* 0x150 */ s32 kind;               /* when it shows: UpdateBeacon, DrawBeacon */
    /* 0x154 */ s32 focusClass;         /* the class the focused object must have for the beacon to become active */
    /* 0x158 */ f32 nearDistance;       /* it becomes active within this distance of the focus */
    /* 0x15C */ f32 farDistance;        /* and stays so up to this one */
    /* 0x160 */ BEACONSOURCE *source;   /* DrawBeacon: where its text comes from */
    /* 0x164 */ s32 active;             /* UpdateBeacon */
    /* 0x168 */ LO *target;
    /* 0x16C */ ALO *head;
    /* 0x170 */ ALO *beam;
    /* 0x174 */ ALO *base;
    /* 0x178 */ s32 heightCameraSerial; /* the camera activation the height was computed for, -1 for none */
    /* 0x17C */ s32 heightValid;        /* UpdateBeaconHeight sets it once the height is worked out */
    /* 0x180 */ f32 height;
    /* 0x184 */ s32 gadget;             /* the gadget that puts the beacon out once it is acquired, -1 for none */
    /* 0x188 */ JOB *job;
};
#endif
