/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GUARDSCRIPTBEH, a guard's script behaviour (a GOAL): it runs a SCRIPT's commands for the guard in GOAL::pstep. SetGuardScript
   (it sets the script, the current command and the resume state), InitGuardScriptBeh, ExitGuardScriptBeh, FGuardScriptDone,
   FGuardScriptWaiting and UpdateGuardScriptBeh read the same offsets. C (flat) and C++ (with GOAL's virtuals and its own slot 15). */
#ifndef SLY2_GUARDSCRIPTBEH_H
#define SLY2_GUARDSCRIPTBEH_H
#include "script.h"
#include "guard.h"
#ifdef __cplusplus
#include "goal.h"
#endif

struct STEPGUARD;

/* where a stopped script goes on: SetGuardScript's last argument */
struct SCRIPTRESUME {
    /* 0x0 */ struct PCMD *pcmd;
    /* 0x4 */ s32 context;
    /* 0x8 */ f32 s;            /* a run along a curve (type 6): SaveGuardScriptState saves GOALFOLLOWCURVE::s, ExecuteGuardScriptCmd gives it back */
};

#ifdef __cplusplus
struct GUARDSCRIPTBEH : GOAL {
    virtual void ExecuteCmd(struct PCMD *pcmd); /* 15: SetGuardScript, UpdateGuardScriptBeh */
#else
struct GUARDSCRIPTBEH {
    u8 unknown_0x0[0x10];
    struct STEPGUARD *pguard; /* the guard: ExitGuardScriptBeh removes sgs 0x21 from it, InitGuardScriptBeh adds it */
    u8 unknown_0x14[0x1C];
#endif
    /* 0x30 */ struct SCRIPT *pscript; /* SetGuardScript */
    /* 0x34 */ s32 context;            /* SetGuardScript: the script, or the resume state's */
    /* 0x38 */ struct PCMD *pcmd;      /* the current command, 0 when done: SetGuardScript, FGuardScriptDone */
    /* 0x3C */ f32 tPause;             /* FGuardScriptWaiting: when a pause (type 5) began */
    /* 0x40 */ s32 fWaiting;           /* FGuardScriptWaiting: the command is not finished; SetGuardScript clears it */
    /* 0x44 */ struct SCRIPTRESUME *presume; /* SetGuardScript: set while the first command runs */
    /* 0x48 */ f32 radGoto;            /* FGuardScriptWaiting: the heading the guard takes when it arrives (type 7) */
    /* 0x4C */ s32 flag;               /* SetGuardScript's third argument */
    /* 0x50 */ struct ANIMREF animref; /* ExecuteGuardScriptCmd (type 14) binds the command's object to it and plays it */
};
#endif
