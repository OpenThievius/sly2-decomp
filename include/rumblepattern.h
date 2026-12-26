/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RUMPAT, a rumble pattern, and RUMINS, one step of it: what RUMBLE::prumpat (rumble.h) points at. C and C++. */
#ifndef SLY2_RUMBLEPATTERN_H
#define SLY2_RUMBLEPATTERN_H
#include "types.h"

/* a step of a rumble pattern: the two actuator bytes sent to scePadSetActDirect (SetRumbleRums, UpdateRumble) and how long it lasts */
struct RUMINS {
    /* 0x0 */ u8 actuators[2];
    /* 0x2 */ u8 field_0x2[2];
    /* 0x4 */ f32 duration;
};
/* a rumble pattern, 0x104 bytes (src/data/rumble_2c2260.cpp holds eleven): UpdateRumble starts over after crumins steps */
struct RUMPAT {
    /* 0x0 */ s32 crumins;
    /* 0x4 */ struct RUMINS arumins[32];
};
#endif
