/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RECON, a recon target of the binoculars (class 46 of retail's table, 0x120 bytes), and BINOCRECON, the binocular recon screen
   that lists the targets (kept at the player's 0x1D40). src/sprbuf-stepguard/ declares both per file. RECON is an XFM (xfm.h):
   InitRecon (func_00203568) calls InitXfm and LoadReconFromBrx calls LoadXfmFromBrx on it; its own fields start
   at 0xE0, where XFM ends. A field is here when two functions agree on it. C++ only. */
#ifndef SLY2_RECON_H
#define SLY2_RECON_H
#include "xfm.h"
#include "job.h"
#include "blot.h"

/* RECON::vis: how much of the way to the target is blocked */
enum RECONVIS {
    RECONVIS_Unknown = 0,
    RECONVIS_Clear = 1,   /* no line of sight is blocked */
    RECONVIS_Hidden = 2,  /* all four are */
    RECONVIS_Partial = 3  /* some are */
};

struct RECON : XFM {
    /* 0xE0 */ f32 radius;        /* LoadReconFromBrx sets 75.0 before loading; it fills radiusDefault from it when that stays 0 */
    /* 0xE4 */ f32 radiusDefault; /* LoadReconFromBrx */
    /* 0xE8 */ f32 radiusScale;   /* LoadReconFromBrx sets 0.25 */
    /* 0xEC */ TASK *ptask;       /* OnReconAdd (func_00203638), SetReconTargetDone, FReconTargetDone, bevy_ui_binoc_recon_202030 (reads its state): the task the recon belongs to */
    /* 0xF0 */ s32 fDone;         /* SetReconTargetDone stores it when there is no task, FReconTargetDone returns it */
    /* 0xF4 */ s32 field_0xF4;    /* InitRecon sets -1; LoadReconFromBrx (the default of idList); bevy_ui_binoc_recon_202768 copies it to the screen */
    /* 0xF8 */ s32 idList;        /* InitRecon sets -2; LoadReconFromBrx replaces -2 by field_0xF4; bevy_ui_binoc_recon_202030 skips a target at -1;
                                     the string id of the name BindTextReconTargetName shows */
    /* 0xFC */ s32 stream;        /* InitRecon sets -1; bevy_ui_binoc_recon_202768 (the stream of the binocular state 9) */
    /* 0x100 */ LO *plink;        /* ShowReconLinks, HideReconLinks, UpdateReconLinkFades, FReconTargetPickable (the linked object) */
    /* 0x104 */ f32 range;        /* LoadReconFromBrx sets 5000.0; UpdateReconLinkFades compares the distance with it */
    /* 0x108 */ s32 vis;          /* a RECONVIS: ProbeReconTargetVisibility sets it, ClearReconVisibility clears it */
    /* 0x10C */ s32 fAlt;         /* bevy_ui_binoc_recon_202d38: the target only shows field_0x110's text */
    /* 0x110 */ s32 field_0x110;  /* InitRecon sets -1 */
    u8 unknown_0x114[0xC];
};

struct BINOCRECON {
    /* 0x0 */ s32 state;
    u8 unknown_0x4[0xC];
    /* 0x10 */ QW posCenter;      /* bevy_ui_binoc_recon_202d38: the middle of the view on the screen */
    /* 0x20 */ QW posEye;         /* bevy_ui_binoc_recon_201f90: the point it tests against each recon volume (FVolumeContainsPoint) */
    /* 0x30 */ s32 ctarget;       /* the targets found: fun_00201dc8 stores CploFindSwObjectsByClass's count; ClearReconVisibility, ShowReconLinks, UpdateReconLinkFades, bevy_ui_binoc_recon_202030 walk them */
    /* 0x34 */ RECON *aptarget[16];
    /* 0x74 */ s32 clist;         /* the targets listed on the screen: bevy_ui_binoc_recon_202030 */
    /* 0x78 */ RECON *aptargetList[5];
    /* 0x8C */ RECON *precon;     /* the target being looked at (bevy_ui_binoc_recon_202768) */
    /* 0x90 */ f32 uCenter;       /* bevy_ui_binoc_recon_202d38: 1 when the target is at the middle of the view, down to 0 */
    /* 0x94 */ f32 uSize;         /* bevy_ui_binoc_recon_202d38: how well the target fills the view, 0 to 1 */
    /* 0x98 */ s32 fSmall;        /* bevy_ui_binoc_recon_202d38: the target is smaller than the view asks for (else larger) */
    /* 0x9C */ f32 tLabel;        /* bevy_ui_binoc_recon_202d38: when label 0x35B was started; it stops after 5 s */
    /* 0xA0 */ s32 grfSaved;      /* bevy_ui_binoc_recon_202768 */
    /* 0xA4 */ void *pobjWipe;    /* fun_00201dc8 stores the object PloFindSwObject_thunk finds for 0x602 (bevy_ui_binoc_recon_202768 reads it as the wipe argument) */
    /* 0xA8 */ struct BINOC *pbinoc; /* the binoculars the screen belongs to: InitBinocHud hands them to InitBinocRecon */
    /* 0xAC */ BLOT *pblotA;      /* fun_00201dc8, bevy_ui_binoc_recon_202768 */
    /* 0xB0 */ BLOT *pblotB;
    /* 0xB4 */ s32 fStop;         /* bevy_ui_binoc_recon_202d38 sets it when every target is done, then stops the binoculars */
    /* 0xB8 */ s32 fInVolume;     /* bevy_ui_binoc_recon_201f90 clears it and sets it when posEye is inside a volume; bevy_ui_binoc_recon_2022d8 returns 1 while it is set */
    /* 0xBC */ s32 sidA;          /* PchzReconName looks the string up by it (PchzStringFromId) */
    /* 0xC0 */ s32 sidB;          /* PchzReconPrompt the same */
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void HideReconLinks(BINOCRECON *precon);
void UpdateReconLinkFades(BINOCRECON *recon);
void bevy_ui_binoc_recon_202768(BINOCRECON *binocRecon, int stateNew);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void bevy_ui_binoc_recon_202030(BINOCRECON *pbinocrecon);
void bevy_ui_binoc_recon_2021f8(BINOCRECON *pbinocrecon);
}
#endif

#endif
