/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK's timer 2 alarms: the slots, and the state at 0x2C5A30 the alarm routines share with their interrupt handler
   (func_00239F28). C and C++. */
#ifndef SLY2_ALARM_H
#define SLY2_ALARM_H
#include "types.h"

typedef struct AlarmSlot {
    /* 0x00 */ struct AlarmSlot *next; /* of the pending list, by time, or of the free list */
    /* 0x04 */ struct AlarmSlot **link; /* the pointer that points here: the head or the next of the entry before (func_00239EF0) */
    /* 0x08 */ u32 id;
    /* 0x0C */ u32 flags;
    /* 0x10 */ s64 interval;
    /* 0x18 */ s64 base;
    /* 0x20 */ s64 time;
    /* 0x28 */ s32 (*callback)(u32, s64, s64, s32, s32);
    /* 0x2C */ s32 globalPointer;      /* the $gp of the code that set the alarm */
    /* 0x30 */ s32 argument;
    u8 unknown_0x34[0xC];
} AlarmSlot;

typedef struct AlarmState {
    /* 0x00 */ volatile s64 ticks;     // volatile-ok: advanced by the alarm interrupt handler func_00239F28 and read by the alarm routines
    /* 0x08 */ s32 field_0x8;
    /* 0x0C */ s32 generation;
    /* 0x10 */ volatile s32 count;     // volatile-ok: alarm count changed by the alarm interrupt handler func_00239F28
    /* 0x14 */ AlarmSlot *freeList;
    /* 0x18 */ AlarmSlot *head;
    /* 0x1C */ volatile s32 current;   // volatile-ok: set and cleared by the alarm interrupt handler func_00239F28
} AlarmState;
#endif
