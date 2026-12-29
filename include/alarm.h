/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK's timer 2 alarms: the slots, and the state at 0x2C5A30 the alarm routines share with their interrupt handler
   (HandleTimerInterrupt). C and C++. */
#ifndef SLY2_ALARM_H
#define SLY2_ALARM_H
#include "types.h"

typedef struct AlarmSlot {
    /* 0x00 */ struct AlarmSlot *next; /* of the pending list, by time, or of the free list */
    /* 0x04 */ struct AlarmSlot **link; /* the pointer that points here: the head or the next of the entry before (RemoveTimerAlarm) */
    /* 0x08 */ volatile u32 id;        // volatile-ok: cleared by the alarm interrupt handler HandleTimerInterrupt when a callback returns -1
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
    /* 0x00 */ volatile s64 ticks;     // volatile-ok: advanced by the alarm interrupt handler HandleTimerInterrupt and read by the alarm routines
    /* 0x08 */ s32 field_0x8;
    /* 0x0C */ volatile s32 generation; // volatile-ok: alarm state shared with the alarm interrupt handler HandleTimerInterrupt
    /* 0x10 */ volatile s32 count;     // volatile-ok: alarm count changed by the alarm interrupt handler HandleTimerInterrupt
    /* 0x14 */ AlarmSlot *freeList;
    /* 0x18 */ AlarmSlot *head;
    /* 0x1C */ volatile s32 current;   // volatile-ok: set and cleared by the alarm interrupt handler HandleTimerInterrupt
} AlarmState;

/* A caller's alarm function while its alarm runs, one of a pool of 64 (g_aalarmcall, free list g_palarmcallFree): func_0023A6C8 and func_0023A7F8
   take one, AlarmCallTrampoline is the alarm callback that calls the function and gives the record back once that returns 0 */
typedef struct AlarmCall {
    /* 0x0 */ struct AlarmCall *next;
    /* 0x4 */ volatile s32 id;         // volatile-ok: written by the alarm callback AlarmCallTrampoline (interrupt context) and by the callers between interrupt disable and enable
    /* 0x8 */ s32 (*function)(s32, s32, s32, s32);
    /* 0xC */ s32 argument;
} AlarmCall;
#endif
