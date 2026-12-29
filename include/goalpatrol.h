/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GOALPATROL: a guard goal that walks a path of nodes and watches for notices (it sets the guard's goals 0x9E watch, 0xA7 follow the
   curve, 0xAC jump, 0xA4 react). Its functions sit at 0x14A178 to 0x14AE38 (Init GoalPatrol_Init, Activate GoalPatrol_Activate, Deactivate
   GoalPatrol_Deactivate, Update GoalPatrol_Update, SetState GoalPatrol_SetState). Same form as goalpost.h's GOALPOSTWATCH, whose NOTICE it uses. C and C++ (GOAL_CLASS: goals.h) */
#ifndef SLY2_GOALPATROL_H
#define SLY2_GOALPATROL_H
#include "goalpost.h"

/* PATHNODE::kind: how the guard goes on from the node (GoalPatrol_StepNode) */
enum PATHNODEK {
    PATHNODEK_Walk = 0,
    PATHNODEK_Jump = 1
};

/* the room of a path's node array */
#define CPATHNODE_MAX 0x100

/* one node of a path, 12 bytes: GoalPatrol_StepNode reads its kind, GoalPatrol_PloCurrentNode its object */
struct PATHNODE {
    s32 kind;
    s32 oid;       /* the id PostPathLoad finds the node's object by */
    /* 0x8 */ struct LO *plo; /* the object the guard walks to: GoalPatrol_PloCurrentNode returns it, GoalPatrol_SetState turns to its position */
};

/* a path (the object PostLoLoad is run on by PostPathLoad): its node array at 0x58 */
struct PATH {
    u8 unknown_0x0[0x50];
    /* 0x50 */ s32 field_0x50;         /* GoalPatrol_InodeChooseTarget: 1 turns the distance along the curve around */
    /* 0x54 */ s32 cnode;              /* AddPathNode adds a node (at most 0x100); GoalPatrol_InodeChooseTarget walks them */
    /* 0x58 */ struct PATHNODE *anode; /* GoalPatrol_StepNode, GoalPatrol_PloCurrentNode */
    /* 0x5C */ struct CRV *pcrv;       /* GoalPatrol_InodeChooseTarget: its control points are the nodes */
};

/* GOALPATROL::state */
enum GOALPATROLSTATE {
    GOALPATROLSTATE_Nil = -1,
    GOALPATROLSTATE_Watch = 0,
    GOALPATROLSTATE_Walk = 1,
    GOALPATROLSTATE_Jump = 2,
    GOALPATROLSTATE_React = 3,
    GOALPATROLSTATE_Hold = 4   /* watches while func_00209098 holds for the guard */
};

#define GOALPATROL_FIELDS \
    /* 0x30 */ s32 state;       /* GoalPatrol_Init writes -1; SetState, Update */ \
    /* 0x34 */ f32 tState;      /* SetState */ \
    /* 0x38 */ struct PATH *ppath; /* GoalPatrol_StepNode, GoalPatrol_PloCurrentNode */ \
    /* 0x3C */ s32 inodeCur;    /* GoalPatrol_Init writes -1; GoalPatrol_StepNode, GoalPatrol_PloCurrentNode, Update compares it with inodeTarget */ \
    /* 0x40 */ s32 inodeTarget; /* GoalPatrol_Init writes -1; GoalPatrol_StepNode, Update stores GoalPatrol_InodeChooseTarget's result */ \
    /* 0x44 */ struct NOTICE *pnotice; /* Update stores PsenseFindNotice's result; SetState (state 3) hands it to GoalReact and reads its delay range */ \
    /* 0x48 */ f32 tActivate;   /* Activate stores the clock */
GOAL_CLASS(GOALPATROL, GOAL, GOALPATROL_FIELDS)

#ifdef __cplusplus
#include "stepguard.h"
/* a guard with an object for it to look at (PostPatrolGuardLoad creates the object, GoalPatrol_UpdateLookAt moves it) */
struct PATROLGUARD : STEPGUARD {
    /* 0x1010 */ LO *ploLookAt;
};
#endif
#endif
