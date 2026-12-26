/* SPDX-License-Identifier: GPL-3.0-or-later */
/* AMMOPICKUP, class 0x6C: an SO that fills an ammunition slot of a vehicle (func_001D3FF0, func_001D22D0, and the functions of
   src/rip-rumble/CopyVehicleGun_file.cpp). C++ only. */
#ifndef SLY2_AMMOPICKUP_H
#define SLY2_AMMOPICKUP_H
#include "so.h"

struct SM;
struct SMA;

struct AMMOPICKUP : SO {
    /* 0x150 */ s32 state;   /* SetAmmopickupState (sets it), UpdateAmmopickup (waits for 0), func_001D3FF0 (2: taken) */
    /* 0x154 */ f32 tState;  /* SetAmmopickupState: the time of the change */
    /* 0x158 */ s32 iammo;   /* the VEHICLE::aammo slot it fills: func_001D3FF0, func_001D22D0 */
    /* 0x15C */ s32 cammo;   /* func_001D3FF0 adds it; func_001D4E68 sets 0x1E */
    /* 0x160 */ SM *psm;     /* PostAmmopickupLoad: the state machine it applies */
    /* 0x164 */ SMA *psma;   /* SetAmmopickupState: its goal follows the state */
};
#endif
