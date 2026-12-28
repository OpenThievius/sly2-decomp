/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STGSWITCH, the staged switch object (the Stg functions of src/mpeg-memcard/): an SO that steps through a list of stage nodes, each
   holding a list of actions. It is class 98 of retail's class table, 0x180 bytes, parent class 48: NewStgSwitch builds it with the vtable
   0x2D4B78, which holds InitStgSwitch, LoadStgSwitchFromBrx and OnStgSwitchAdd. Layout from RunStgSwitch (reads istage, cstage,
   anode, ploHit, kind) and the writers AddStgSwitchStage, SetStgSwitchHitter and SetStgSwitchStageHits (two or more functions agree on each field below). C++ only. */
#ifndef SLY2_STGSWITCH_H
#define SLY2_STGSWITCH_H
#include "so.h"
#include "dl.h"

#define CID_STGSWITCH 0x62
/* The stage ids StepStgSwitch treats specially: before the first stage and after the last. */
#define OID_STGSWITCH_RESET 0x609
#define OID_STGSWITCH_FINISH 0x60A

/* STGENT::kind */
enum STGENTK {
    STGENTK_AddObject = 0,
    STGENTK_RemoveObject = 1,
    STGENTK_ShowGlob = 2,
    STGENTK_HideGlob = 3,
    STGENTK_EnablePart = 4,
    STGENTK_DisablePart = 5,
    STGENTK_SelectObject = 6, /* the object the later actions of the stage act on or at */
    STGENTK_ExplodeObject = 7,
    STGENTK_JoltCamera = 8,
    STGENTK_RumblePad = 9,
    STGENTK_DifficultyBreak = 10, /* added by AddStgActionSound; arg is the prize count OnDifficultyBreak takes */
    STGENTK_SpliceEvent = 11,
    STGENTK_TaskStates = 12
};
/* one bit per STGENTK: the kinds whose arg is the oid of an object */
#define GRFSTGENTK_OBJECT 0xC3
/* STGSWITCH::grfFx */
enum GRFSTGFX {
    GRFSTGFX_Cancel = 1,
    GRFSTGFX_Jolt = 2,
    GRFSTGFX_Rumble = 4,
    GRFSTGFX_Break = 8
};
enum {
    CSTGCLASS_MAX = 8,
    CSTGNODE_MAX = 0x20
};
/* One action of a stage (8 bytes): StepStgSwitch runs it forward or backward by kind (0 and 1 Add and Remove an object found by arg,
   2 to 5 call the stage helpers), LoadStgSwitchFromBrx copies the kind 0xC ones' payload. */
struct STGENT {
    s32 kind;
    union {
        s32 arg;  /* kinds 0 to 5: the object's oid or the helper's argument */
        void *pv; /* kind 0xC: a payload of two words: AddStgActionTaskStates fills it, LoadStgSwitchFromBrx copies it */
    };
};
/* One class a hitter may be of (8 bytes): AddStgSwitchClass appends, FAbsorbStgSwitchWkr matches the toucher against cid. */
struct STGCLASS {
    s32 cid;
    s32 field_0x4;
};

/* One stage, 0x10 bytes: AddStgSwitchStage fills id, fForward and the action list (room for 0x20 words); RunStgSwitch reads fForward and count. */
struct STGNODE {
    s32 id;       /* AddStgSwitchStage, RunStgSwitch */
    s32 fForward; /* AddStgSwitchStage sets 1, SetStgSwitchStageHits sets the hit count, RunStgSwitch */
    s32 count;
    union {
        void *ents;       /* AddStgSwitchStage allocates it from the allocation stack */
        STGENT *aent;     /* the same word as its array of actions: StepStgSwitch, LoadStgSwitchFromBrx */
    };
};

struct STGSWITCH : SO {
    /* 0x150 */ s32 cclass;     /* reader: AddStgSwitchClass (up to 8), FAbsorbStgSwitchWkr, LoadStgSwitchFromBrx (copies cclass * 8 bytes of aclass) */
    /* 0x154 */ STGCLASS *aclass; /* the same three */
    /* 0x158 */ s32 fPending;   /* reader: StepStgSwitch (a method of STGSWITCH) clears it once the stages have run */
    /* 0x15C */ s32 istage;     /* AddStgSwitchStage copies the stage count into it; SetStgSwitchStageHits tests -1; RunStgSwitch */
    /* 0x160 */ s32 cstage;     /* AddStgSwitchStage counts up to 0x20; RunStgSwitch */
    /* 0x164 */ STGNODE *anode; /* AddStgSwitchStage, RunStgSwitch */
    /* 0x168 */ s32 grfFx;      /* RunStgSwitch sets it from the switch's kind; RunStgSwitchStage picks the stage's effects by its bits 2, 4 and 8 */
    /* 0x16C */ LO *ploHit;     /* SetStgSwitchHitter, RunStgSwitch */
    /* 0x170 */ s32 kind;       /* SetStgSwitchHitter, RunStgSwitch */
    /* 0x174 */ struct DLE dle; /* GoalPatrol_UpdateLookAt */
};
SLY2_SIZE_CHECK(STGSWITCH, 0x180);
SLY2_OFFSET_CHECK(STGSWITCH, cclass, 0x150);

#ifdef __cplusplus
/* Functions that several sources call. */
struct LO;

extern "C" {
void SetStgSwitchHitter(STGSWITCH *pstgswitch, LO *plo, int kind);
}
#endif

#endif
