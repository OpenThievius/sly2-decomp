/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SCRIPT, a script object, and its commands. A SCRIPT is an LO (0x50 bytes; InitScript calls InitLo, PostLoadScript PostLoLoad)
   that keeps its commands in a singly linked list at 0x50 (InitScript: InitSl with the link at 0x18; PcmdAllocScript appends).
   A command is a 0x20-byte entry of a slot heap (B_003E1548): type at 0x0, the object id at 0x4, the arguments from 0x8,
   the link at 0x18. The arguments depend on the type: PcmdAllocScript's callers AddScriptRun (6), AddScriptGoto (7),
   func_00170B60 (1) and func_00170BA0 (2) each fill their own. C and C++. */
#ifndef SLY2_SCRIPT_H
#define SLY2_SCRIPT_H
#include "types.h"
#include "sl.h"
#include "bytes8.h"

struct SCRIPT {
    u8 unknown_0x0[0x50];
    SL slPcmd; /* InitScript (InitSl, link 0x18), PcmdAllocScript (AppendSlEntry) */
};

/* PCMD::type: the kinds whose meaning is known, from the AddScript* function that makes one or the case of ExecuteGuardScriptCmd
   that runs it */
enum PCMDK {
    PCMDK_Context = 0,  /* AddScriptContext: the object the following commands look names up from */
    PCMDK_Teleport = 3,
    PCMDK_Pause = 5,    /* AddScriptPause */
    PCMDK_Run = 6,      /* AddScriptRun */
    PCMDK_Goto = 7,     /* AddScriptGoto */
    PCMDK_Aseg = 8,     /* AddScriptAseg */
    PCMDK_Label = 9,    /* AddScriptLabel */
    PCMDK_Jump = 10,    /* AddScriptJump: goes on at a label */
    PCMDK_Leap = 13,    /* the guard jumps to the object */
    PCMDK_Anim = 14,    /* the guard plays an animation */
    PCMDK_Alarm = 15    /* the object's alarm */
};

struct PCMD {
    s32 type;  /* PCMDK; PcmdAllocScript stores its second argument */
    s32 oid;   /* PcmdAllocScript stores its third argument */
};

/* a command as the list holds it, its arguments left out: ResolveScriptObjects and UpdateGuardScriptBeh walk the links */
struct PCMDNODE {
    struct PCMD pcmd;
    u8 unknown_0x8[0x10];
    /* 0x18 */ struct PCMDNODE *pcmdNext;
};

struct PCMDPAUSE { /* type 5 */
    struct PCMD pcmd;
    f32 dtPause; /* AddScriptPause's argument; FGuardScriptWaiting ends the wait after it */
};

struct PCMDVALUE { /* types 13, 14 and 15 */
    struct PCMD pcmd;
    s32 value; /* AddScriptLeap, AddScriptAnim and AddScriptAlarm store their third argument */
};

struct PCMDRUN { /* type 6 */
    struct PCMD pcmd;
    s32 field_0x8; /* AddScriptRun's third argument */
    s32 field_0xC; /* AddScriptRun's fourth argument */
};

struct PCMDGOTO { /* type 7 */
    struct PCMD pcmd;
    /* 0x8 */ QW *ppos;   /* ExecuteGuardScriptCmd: the place to go when oid is -1 */
    /* 0xC */ f32 radGoto; /* the same: the heading to take there */
    s32 field_0x10; /* AddScriptGoto's fourth argument */
    f32 field_0x14; /* AddScriptGoto's float argument */
};

struct PCMDPAYLOAD { /* types 1 and 2 */
    struct PCMD pcmd;
    struct BYTES8 payload; /* func_00170B60 and func_00170BA0 copy 8 bytes here */
};
#endif
