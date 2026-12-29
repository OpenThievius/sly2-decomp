/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BLOT, a sprite object of the menus and the job screens (a blot: SetBlotState, UpdateBlotMovie, LoadBlotFromBrx): an LO with a
   movie or a streamed record, the label ids it plays (0x70 to 0x78) and a list of up to ten label ids at 0xCC. The two classes
   below (JOBBLOT, RESTARTBLOT) are the blots of the job list and of the restart prompt; their own fields start at 0x110.
   A field is here when two of the functions of the 0x211148 module agree on it or the function is one of the blot's own virtuals
   (Update of the two subclasses, PostLoad, LoadFromBrx). The 8-byte gap at 0x108 stands for fields no function has read.
   BLOTVIEW is the flat view Blot_Construct writes through (it sets the vtable pointer by hand, as a compiler-made constructor
   would). C++ only. */
#ifndef SLY2_BLOT_H
#define SLY2_BLOT_H
#include "types.h"
#include "dl.h"
#include "lo.h"
#include "sl.h"
#include "job.h"
#include "cmpeg.h"

struct BLOTSTREAM;
struct MOVIECHAR;

/* BLOT::blots */
enum BlotState {
    BLOT_STATE_RELEASED,
    BLOT_STATE_HIDDEN,
    BLOT_STATE_VISIBLE,
    BLOT_STATE_APPEARING,
    BLOT_STATE_DISAPPEARING
};

/* BLOT::field_0x64, the state asked for */
enum WantedBlotState {
    WANTED_BLOT_HIDDEN = 1,
    WANTED_BLOT_VISIBLE = 2
};

/* BLOT::field_0xA8: the modal list holds the blots in the listed state */
#define BLOT_MODAL_LISTED 0
#define BLOT_MODAL_NONE (-1)

struct BLOT : LO {
    virtual void Select(s32 selector);  /* 49: called with -1 by SetBlotLabelList, SetBlotLabelListFromRef, PostBlotLoad, JobBlot_Update; PauseMenu_SetState
                                           passes a page's selector words (pausemenu.h) */
    virtual void Hide();                /* 50: JobBlot_Update (when every task is complete), bevy_jobs_restart_current; PauseMenu_Update hides a page's blot */
    /* 0x50 */ s32 field_0x50;          /* LoadBlotFromBrx: LoadMovieDictionary writes it */
    /* 0x54 */ MOVIECHAR *achar;        /* character dictionary, written by LoadMovieDictionary */
    /* 0x58 */ s32 blots;               /* SetBlotState' state: LoadBlotFromBrx sets 0 (streamed) or 1 (movie); Blot_Show, bevy_jobs_restart_current test 2 */
    /* 0x5C */ f32 time;                /* bevy_jobs_restart_current: the prompt waits 0.5 s after it */
    /* 0x60 */ s32 tagState;           /* reader: SetBlotState (the blot's own state setter) stores B_002BE538's tag */
    /* 0x64 */ s32 field_0x64;          /* readers: Menu52D_FShowing (the menu's blot is ready when it and blots are 2), MemcardMenu_Update (MENUOBJECT) */
    /* 0x68 */ f32 tLast;              /* readers: UpdateBlotMovie compares it with the clock's time, SetTimerTimers writes g_2ddf0c */
    u8 unknown_0x6C[0x1];
    /* 0x6D */ u8 field_0x6D;           /* PostBlotLoad selects -1 when it is set */
    u8 unknown_0x6E[0x2];
    /* 0x70 */ s32 labelVisible;        /* Blot_Show, LoadBlotFromBrx (0x310) */
    /* 0x74 */ s32 labelAppear;         /* the same (0x30F) */
    /* 0x78 */ s32 labelDisappear;      /* the same (0x311) */
    /* 0x7C */ s32 cur;                 /* Blot_Construct, LoadBlotFromBrx set -1 */
    /* 0x80 */ u16 csprite;             /* readers: SeekBlotLabel, SeekBlotLabelTime, SetBlotLabelTransform (the count of the sprites asprite points at) */
    u8 unknown_0x82[0x2];
    /* 0x84 */ sptr asprite;            /* Blot_Show passes it to HasSpriteLabel */
    /* 0x88 */ f32 labelTime;           /* readers: UpdateBlotMovie adds the frame time while a label plays, StopBlotLabel clears it */
    /* 0x8C */ s32 field_0x8C;         /* reader: ShowCountdownBlot clears it (it calls this blot's Select(-1) next) */
    /* 0x90 */ f32 dwell;               /* LoadBlotFromBrx reads it from the stream */
    /* 0x94 */ s32 height;              /* LoadBlotFromBrx, PostBlotLoad */
    /* 0x98 */ s32 width;               /* the same */
    /* 0x9C */ f32 field_0x9C;          /* PostBlotLoad: 2048 minus half the height scaled to 640 */
    /* 0xA0 */ f32 field_0xA0;          /* PostBlotLoad: 2048 minus half the width scaled by 0.4545 */
    /* 0xA4 */ s32 order;              /* reader: IsBlotCovered (a blot is obscured by one with a larger value), InitCharacterMovieText copies it;
                                          AddBlotMaskPass shifts it left by 18 into a DMA record's depth */
    /* 0xA8 */ s32 field_0xA8;          /* PostBlotLoad sets -1 */
    /* 0xAC */ s32 modal;               /* readers: PlayBlotLabel, StopBlotLabel (SetBlotModal when set) */
    /* 0xB0 */ s32 fSlowsClock;         /* reader: SetBlotState slows the game clock while the blot is active; Menu52D_PostLoad, JobMenu_PostLoad, MemcardMenu_PostLoad set it to 1 on the menu's blot */
    /* 0xB4 */ DLE dleModal;            /* SW::dlBlotModal (Sw_Construct: ibDle 0xB4): IsBlotCovered walks it */
    /* 0xBC */ s32 field_0xBC;          /* LoadBlotFromBrx reads it from the stream; PostBlotLoad finds the world's font when it is set */
    /* 0xC0 */ BLOTSTREAM *pstream;     /* LoadBlotFromBrx: the streamed record */
    /* 0xC4 */ void *palloc;            /* LoadBlotFromBrx: g_arenaBlotStream (streamed) or g_arenaBlotMovie (movie) */
    /* 0xC8 */ BLOT *pblotSelf;         /* PostBlotLoad */
    /* 0xCC */ s32 alabel[10];          /* SetBlotLabelList copies up to ten ids in, SetBlotLabelListFromRef fills it; Blot_Construct sets -1 */
    u8 unknown_0xF4[0x4];
    /* 0xF8 */ struct AFFINE2D *field_0xF8; /* the transform of the whole blot (fbsprite.h): SetBlotTransform allocates it, SPRITEMOVIE::pxf; ReleaseBlotMovie (SetBlotState' state 0) clears it */
    /* 0xFC */ SL sl;                   /* Blot_Construct: InitSl(.., 0x68) */
    u8 unknown_0x108[0x8];
};

/* what LoadBlotFromBrx allocates (0x50 bytes) for a streamed blot: it points back at the blot at 0x40. The entries are linked through
   the word at 0x4C (AppendSlEntry on g_sw_slStream, the list PrepareBlotMovie and FBlotListQuiet walk); start and end are the arena
   marks of the blot's movie (PrepareBlotMovie stores them, ReleaseBlotMovie clears them) */
struct BLOTSTREAM : MOVIE {         /* the first 0x40 bytes are a movie record (cmpeg.h): PrepareBlotMovie hands it to CFileLocation::Set,
                                       as CMpeg does with its queued movies */
    /* 0x40 */ BLOT *pblot;
    /* 0x44 */ s32 start;
    /* 0x48 */ s32 end;
    /* 0x4C */ BLOTSTREAM *pnext;
};

/* the job list's blot: its Update counts the tasks of two lists of up to 16. JobBlot_AddOptionalJob and JobBlot_AddRequiredJob write a slot's
   object id, JobBlot_PostLoad finds the task it names. */
struct TASKSLOT {
    s32 oid;
    TASK *ptask;
};
struct JOBBLOT : BLOT {
    /* 0x110 */ s32 ctaskOptional;      /* JobBlot_AddOptionalJob, JobBlot_PostLoad, JobBlot_Update */
    /* 0x114 */ TASKSLOT ataskOptional[16];
    /* 0x194 */ s32 ctaskRequired;      /* JobBlot_AddRequiredJob, JobBlot_PostLoad, JobBlot_Update */
    /* 0x198 */ TASKSLOT ataskRequired[16];
};
SLY2_SIZE_CHECK(JOBBLOT, 0x218); /* func_00112C90 allocates 0x220, the size rounded up to 16 */
SLY2_OFFSET_CHECK(JOBBLOT, ctaskRequired, 0x194);

/* the restart prompt's blot */
struct RESTARTBLOT : BLOT {
    /* 0x110 */ s32 field_0x110;        /* bevy_jobs_restart_current sets 1 on every update; PromptBlot_Show sets it once it gives the controls back */
    /* 0x114 */ s32 field_0x114;        /* tested for 0 before the world's current job is restarted */
};

/* the flat view of a BLOT for Blot_Construct: words 0 and 4 are BASIC's, the vtable pointer at 0xC */
struct BLOTVIEW {
    s32 field_0x0;
    s32 field_0x4;
    u8 unknown_0x8[0x4];
    void *vtable;
    u8 unknown_0x10[0x7C - 0x10];
    s32 cur;
    u8 unknown_0x80[0xCC - 0x80];
    s32 alabel[10];
    u8 unknown_0xF4[0x8];
    SL sl;
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void PlayBlotLabel(BLOT *blot, int label);
void ResetBlotVisibleTime(BLOT *);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct SLOT;

extern "C" {
void PlayBlotSpriteLabelAtDepth(BLOT *blot, int label, int depthId);
int RestartSpriteAtDepthOnLabel(BLOT *blot, int spriteIndex, int labelIndex, int depthId, int slotCount, SLOT *slots);
int RestartSpriteOnLabel(BLOT *blot, int spriteIndex, int labelIndex, int slotCount, SLOT *slots);
void SetBlotModal(BLOT *blot, s32 state);
void SwitchBlotSpriteLabel(BLOT *blot, s32 label, s32 *currentLabel);
}
#endif

#endif
