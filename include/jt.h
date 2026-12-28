/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JT, the player: class 52 of retail's class table, 0x1320 bytes, derived from STEP (include/step.h). It has no factory of its
   own: Sly (class 53, 0x2060 bytes, NewSly), Murray (54, 0x1B00) and Bentley (55, 0x1880) derive from it, and InitBentley
   calls InitJt, the init Sly's vtable keeps (slot 7). Its vtable adds slots 88 to 105. Sly 1 names the player JT (sly1
   include/jt.h, CC0), and so do the functions recovered from it.

   InitJt starts the player's parts in place (InitJmp at 0x2C0, InitAttach at 0x4C0, func_0019F3E8 at 0x9E0, InitJtZap at 0xDF0,
   the binoculars at 0xF00, InitJtPipe at 0xF50, func_00144638 at 0xFD0, CarryThrow_Init at 0x11B0); their fields are declared
   flat here, at their offsets in JT, until the parts get types of their own. A field is read or set by a JT method (its
   vtable slot is given), by a function that calls one of JT's own slots on the object (88 and up exist only in JT's
   family), by one whose other fields agree with those, or by two other readers that agree. C++ only. */
#ifndef SLY2_JT_H
#define SLY2_JT_H
#include "step.h"
#include "lm.h"
#ifndef __mips__
#include "jtzappart.h" /* JTZAP: on a host the zap part is a member of JT (zap, below) */
#endif

#define CID_JT 0x34 /* JT's class in the class table (FIsBasicDerivedFrom) */

struct STEPGUARD;
struct LOOT;
struct SM;
struct GADGETSTATE;
struct SEQNODE;
struct GADGETOBJ;
struct JMPASEGA;
struct GEOM;
struct ACTVAL;
struct TN;
struct ASEG;
struct ASEGA;
struct ASEGBL;
struct BLOT;
struct BINOC;
struct LOOKAT;

/* One of the player's three gadget slots: LoadJtGadgetSlots fills gadget from the level data, three 0xC-byte entries. */
struct GADGETSLOT {
    /* 0x0 */ s32 gadget;
    union {
        /* 0x4 */ void *ppool;  /* UseSlyGadget: PloLeaseCloneObject leases the gadget object from this pool (BENTLEYSLOT::ppool) */
        /* 0x4 */ s32 state;    /* in JT::aslot: SetJtGadgetSlotState, EquipJtGadget, UpdateJtGadgets */
    };
    union {
        /* 0x8 */ struct LO *plo; /* UseSlyGadget tests it and attaches to it; SetGadgetSlotLo subscribes to it */
        /* 0x8 */ f32 tState;     /* in JT::aslot: SetJtGadgetSlotState, EquipJtGadget: the clock when the state last changed */
    };
};

/* One object PostJtLoad removes from the world, 8 bytes. */
struct JTLOENTRY {
    struct LO *plo;
    /* 0x4 */ f32 tSplash; /* UpdateJtWater: the time of the object's last splash */
};

struct JT : STEP {
    virtual void SetMode(int mode);     /* 88: SetBentleyMode (Bentley); func_0023C820 in Sly's vtable, as are 89 to 92, 94 and 103.
                                           JT_StartPose, StartAttach, FAbsorbHbskWkr pass one int */
    virtual int Slot89();               /* 89: JT_FPosing tests the result against 5 and 6 */
    virtual void Slot90();
    virtual void Slot91();
    virtual int Slot92(); /* 92: UpdateJtStand tests the result */
    virtual void Slot93();              /* 93: func_00140EB0; ZapContinue calls it without arguments */
    virtual int Slot94(); /* 94: func_00135FF0 (Bentley) returns 0 or 1; SetBinocState tests it */
    virtual void SetFocus(int prioNear, struct STEPGUARD *pguardNear, int prioBest, struct STEPGUARD *pguardBest); /* 95: SetJtFocus; UpdateJtFocus */
    virtual void PredictLead(struct LEAD *plead, float dt); /* 96: PredictLoLead; GoalAnimLeap_SetState passes a 0x30-byte LEAD; the lead comes first (PredictSlyLead(self, plead, dt), GoalAnimLeap_UpdateAct) */
    virtual void Slot97(float *ppos);   /* 97: func_00141588; GetJtCpdefi passes a four-float output */
    virtual int Slot98();               /* 98: func_001409B8; func_00140750 uses the int it returns (0, 1, 2 or -1) */
    virtual int FCanUseGadget(int gadget); /* 99: func_00141C00, FBentleyCanUseGadget; UpdateLookRig */
    virtual void UseGadget(int gadget); /* 100: UseJtGadget, UseBentleyGadget; SetJtGadgetSlotState */
    virtual void DrainGadget(void *pslot); /* 101: DrainJtGadget; UpdateJtGadgets passes the slot it drains (signature from that caller) */
    virtual void Slot102(int gadget);   /* 102: func_00141E28; SetJtGadgetSlotState when a gadget slot leaves state 1 */
    virtual const char *Slot103();      /* 103: LoadJtGadgetSlots reads the name it returns */
    virtual void Slot104();             /* 104: func_00141E30 */
    virtual void Slot105();             /* 105: func_00141E70, UpdateBentleyGadgetGlob */
    /* The parts InitJt starts in place, as the pointers the part's own functions take (their layouts are local to those files): the
       JMP at 0x2C0 (FJmpAllowsGadget), the attachment at 0x4C0 (FAttachAllowsGadget) and the pipe at 0xF50 (FPipeAllowsGadget) */
    void *PvJmp() { return (char *)this + 0x2C0; }
    void *PvAttach() { return (char *)this + 0x4C0; }
    void *PvPipe() { return (char *)this + 0xF50; }
    void *PvPart9E0() { return (char *)this + 0x9E0; }   /* InitJt starts func_0019F3E8's part here */
#ifdef __mips__
    void *PvZap() { return (char *)this + 0xDF0; }       /* InitJtZap's part */
#else
    void *PvZap() { return &zap; }                       /* InitJtZap's part: a member on a host, whose JT layout is not retail's */
#endif
    void *PvBinoc() { return (char *)this + 0xF00; }     /* the binoculars */
    void *PvAttachCarry() { return (char *)this + 0x900; } /* in the attachment: Carry_PutDown and Carry_NIgnoreIntersection take it (its object is pcarried, 0x9A0) */
    void *PvVjoy() { return (char *)this + 0xFD0; }      /* the virtual joystick InitJt starts with func_00144638: UpdateJt passes it to
                                                           UpdateJtVjoyWarp and FJtVjoyWarping, GoalFollowCrvVjoy steers it (SetJtVjoyAnchor) */
    void *PvCarry() { return (char *)this + 0x11B0; }    /* CarryThrow_Init's part */
    void *PvBinocHud() { return (char *)this + 0xF24; } /* the binoculars' hud (BINOCHUD at BINOC + 0x24): SetReconTargetDone passes it to FindBinocHudTask */
    /* The JMP InitJt starts at 0x2C0 (jmp.h JMP, whose fields InitJmp and the jump's own functions read or set: certain) */
    /* 0x2C0 */ struct JT *pjtJmp; /* JMP::pjt: InitJmp stores its argument */
    /* 0x2C4 */ s32 field_0x2C4; /* in the JMP (JMP::kind, InitJmp sets -1): SetMurrayMode (Murray slot 88) */
    /* 0x2C8 */ s32 field_0x2C8; /* JMP::field_0x8: StartJmpDirectionAseg picks the direction animation by it */
    /* 0x2CC */ struct JMPASEGA *pasegaJmp; /* JMP::pasega: the jump's own functions */
    u8 unknown_0x2D0[0x4];
    /* 0x2D4 */ f32 field_0x2D4; /* JMP::field_0x14: UpdateJmpBodyState stores it into sPipe */
    u8 unknown_0x2D8[0x4];
    /* 0x2DC */ s32 jmpState; /* the jump state, in the JMP InitJt starts at 0x2C0: FInvulnerableJt (slot 76), func_00143C78 (85), func_00141588 (97) */
    /* 0x2E0 */ f32 tJmpState; /* the time the jump state was entered: JMP::tState (jmp.h, StartJmpDirectionAseg_file.cpp), JT + 0x2C0 + 0x20; reader: func_00149010 */
    /* 0x2E4 */ s32 field_0x2E4; /* JMP::field_0x24: the jump's update sets 1 */
    /* 0x2E8 */ s32 field_0x2E8; /* JMP::field_0x28: the jump's update tests and clears it; StartNextSeqnodeRecord sets it, LaunchJtToTarget clears it */
    /* 0x2EC */ s32 jmpPending; /* JMP::pending: the jump's own functions; LaunchJtToTarget clears it */
    /* 0x2F0 */ s32 fJmpStarted; /* JMP::fStarted: the jump's own functions */
    /* 0x2F4 */ f32 gainJmp; /* JMP::gain: LaunchJtToTarget stores it */
    u8 unknown_0x2F8[0x4];
    /* 0x2FC */ f32 field_0x2FC;              /* SetJtState compares it with the z of the world position */
    /* 0x300 */ s32 field_0x300; /* JMP::field_0x40: the jump's update tests 3; LaunchJtToTarget sets 3 */
    u8 unknown_0x304[0x2C];
    /* 0x330 */ s32 field_0x330; /* GoalPartnerAttackMurray_Update: a leader with this set cannot be followed */
    u8 unknown_0x334[0x2C];
    /* 0x360 */ QW velocityJump; /* in the JMP (JMP + 0xA0): UpdateJtStateTransitions stores the launch velocity without its up part */
    u8 unknown_0x370[0xC];
    /* 0x37C */ struct LO *field_0x37C; /* InsertTargetCandidate excludes this object from the target list */
    u8 unknown_0x380[0x8];
    /* 0x388 */ struct GEOM *pgeomJmpEdge; /* JMP::pgeomEdge */
    u8 unknown_0x38C[0x4];
    /* 0x390 */ QW posJmpEdge; /* JMP::posEdge */
    /* 0x3A0 */ QW dirJmpEdge; /* JMP::dirEdge */
    /* 0x3B0 */ QW field_0x3B0; /* JMP::vecF0: InitJmp copies the constants at 0x2BF740 */
    /* 0x3C0 */ s32 field_0x3C0; /* JMP::field_0x100 */
    /* 0x3C4 */ s32 field_0x3C4; /* JMP::field_0x104 */
    /* 0x3C8 */ f32 field_0x3C8; /* JMP::field_0x108: InitJmp sets -60 */
    /* 0x3CC */ f32 field_0x3CC; /* JMP::field_0x10C: InitJmp sets -50 */
    /* 0x3D0 */ f32 field_0x3D0; /* JMP::field_0x110: InitJmp sets 75 */
    /* 0x3D4 */ f32 field_0x3D4; /* JMP::field_0x114: InitJmp sets 50 */
    /* 0x3D8 */ f32 field_0x3D8; /* JMP::field_0x118 (InitJmp sets -150); InitBentley (Bentley slot 7) sets -70 */
    /* 0x3DC */ f32 field_0x3DC; /* JMP::field_0x11C: InitJmp sets 75 */
    /* 0x3E0 */ void *apasegJmpA[5]; /* JMP::apasegA: StartJmpDirectionAseg, the direction animations */
    /* 0x3F4 */ void *apasegJmpB[5]; /* JMP::apasegB: StartJmpDirectionAseg (state 2), UpdateJmpBodyState */
    u8 unknown_0x408[0x1C];
    /* 0x424 */ f32 field_0x424; /* JMP::field_0x164: InitJmp sets 1 */
    u8 unknown_0x428[0xC];
    /* 0x434 */ s32 field_0x434; /* GetJtCpdefi (JT slot 50) */
    u8 unknown_0x438[0x58];
    /* 0x490 */ QW field_0x490; /* WarpJtToSafePoint copies the safe point it warps to here: its first quadword (the object and a flag) */
    /* 0x4A0 */ QW field_0x4A0; /* WarpJtToSafePoint: the safe point's second quadword */
    /* 0x4B0 */ struct ACTVAL *pactvalJmp; /* JMP::pactval */
    u8 unknown_0x4B4[0xC];
    /* The attachment InitJt starts at 0x4C0 (attach.h ATTACH, whose own functions InitAttach, LoadAttach and StartAttach read or set: certain) */
    /* 0x4C0 */ struct JT *pjtAttach; /* ATTACH::pjt: InitAttach stores its argument */
    /* 0x4C4 */ f32 tAttach; /* ATTACH::t: StartAttach stores the clock */
    /* 0x4C8 */ s32 attachKind; /* in the attachment InitJt starts at 0x4C0: func_00143C78 (85); BindTextCarriedName, UpdateSndMix */
    /* 0x4CC */ s32 field_0x4CC; /* GetSlyCpdefi (Sly slot 50) */
    u8 unknown_0x4D0[0x4];
    /* 0x4D4 */ struct ATTACHEDOBJ *field_0x4D4; /* in the attachment: AdjustSlyNewXp (Sly slot 55) tests its word at 0x1BC; the object's class is not recovered */
    /* 0x4D8 */ void *imemberAttach; /* StartAttach: target-list member or jump-attach record; InsertTargetCandidate reads its group */
    /* 0x4DC */ f32 uAttach; /* UpdateJtBalance: EvaluateCrvFromU on the rail; SetAttachSubstate: FindCrvClosestPointAll sets it */
    /* 0x4E0 */ f32 valueAttach; /* ATTACH::value: AddAttachSafePoint passes it to AddSafePointOnMember; MatchJtXmgRail reads it as the arc length on the rail (two readers) */
    /* 0x4E4 */ s32 fAttachReverse; /* UpdateJtBalance negates the lean while it is set; SetAttachSubstate sets it from the heading along the rail */
    u8 unknown_0x4E8[0xC];
    /* 0x4F4 */ s32 attachMode; /* in the attachment InitJt starts at 0x4C0: AdjustCmCpdefi switches on it after testing the object is class 0x34 (JT) */
    u8 unknown_0x4F8[0x8];
    /* 0x500 */ QW field_0x500; /* UpdateCptn: while attachMode is 2, the camera's offset springs toward this point less the nose */
    u8 unknown_0x510[0x4];
    /* 0x514 */ void *apasegAttach[5]; /* ATTACH::apaseg: PasegAttachBase picks the kind's animation; BindJtStepAseg (Sly slot 90) takes [3] in states 21 and 22 */
    /* 0x528 */ struct TN *ptnAttach; /* ATTACH::ptn: LoadAttach creates it; ResetJtDynamicTunnel */
    u8 unknown_0x52C[0x104];
    /* 0x630 */ QW vecBlendAttachA; /* ATTACH::vecBlendA: LoadAttach */
    u8 unknown_0x640[0x170];
    /* 0x7B0 */ f32 awAttachLean[9]; /* UpdateJtBalance: the rail lean's blend, three segments of three weights (LoadAttach: ATTACH::asegblA) */
    /* 0x7D4 */ struct ASEGBL *pasegblAttachLean; /* UpdateJtBalance reblends it (LoadAttach: ATTACH::asegblB) */
    /* 0x7D8 */ f32 uAttachLean;  /* UpdateJtBalance (GSmoothA); SetAttachSubstate clears both */
    /* 0x7DC */ f32 duAttachLean;
    u8 unknown_0x7E0[0x110];
    /* 0x8F0 */ QW vecBlendAttachB; /* ATTACH::vecBlendB: LoadAttach */
    /* The carry part at 0x900 (carrypart.h CARRYPART, PvAttachCarry, in the attachment; its own functions read or set these: certain) */
    /* 0x900 */ struct JT *pjtCarry; /* CARRYPART::pjt: Carry_Attach */
    u8 unknown_0x904[0x30];
    /* 0x934 */ struct LO *psourceCarry; /* CARRYPART::source: Carry_Attach */
    u8 unknown_0x938[0x4C];
    /* 0x984 */ struct LO *ploCarryTarget; /* CARRYPART::plo (Carry_NIgnoreIntersection) and ATTACH::carryTarget (StartAttach): two readers */
    u8 unknown_0x988[0x8];
    /* 0x990 */ s32 field_0x990; /* CARRYPART::field_0x90: Carry_Init sets -1 */
    /* 0x994 */ void *pactCarryA; /* CARRYPART::act94: Carry_Attach, Carry_Detach, Carry_PutDown release the three acts together */
    /* 0x998 */ void *pactCarryB; /* CARRYPART::act98 */
    /* 0x99C */ void *pactCarryC; /* CARRYPART::act9C */
    /* 0x9A0 */ struct SO *pcarried; /* in the attachment: BindTextCarriedName, after testing the object is class 52 */
    /* 0x9A4 */ s32 stateCarry; /* CARRYPART::state: Carry_Init sets -1 */
    u8 unknown_0x9A8[0x14];
    /* 0x9BC */ s32 field_0x9BC; /* UseSlyGadget (Sly slot 100) */
    /* 0x9C0 */ s32 fAttachNoHold; /* ATTACH::noHold: StartAttach sets it for kinds 11 and 12; AttachJtToTarget sets 1 before a kind 6 attach (two readers) */
    /* 0x9C4 */ void *ptemplateTargetIndicator; /* UpdateSwTargetList spawns an indicator from it for a new candidate */
    u8 unknown_0x9C8[0x18];
    /* 0x9E0 */ struct JT *pjtPart9E0; /* func_0019F3E8, the part's initialiser, stores its argument (InitJt passes the player) */
    /* 0x9E4 */ s32 field_0x9E4; /* in the part InitJt starts at 0x9E0: JT_TranslateToPos (STEP slot 29) clears it */
    u8 unknown_0x9E8[0x408];
    /* The zap part InitJt starts at 0xDF0, 0x110 bytes to the binoculars (jtzappart.h JTZAP, whose fields the zap part's own
       functions read or set: certain) */
#ifdef __mips__
    /* 0xDF0 */ struct JT *pjtZap; /* JTZAP::pjt */
    /* 0xDF4 */ s32 zapState; /* in the zap state InitJt starts at 0xDF0: UpdateJt (16), func_00143C78 (85) */
    /* 0xDF8 */ f32 tZapState; /* JTZAP::tState: UpdateZapPost */
    /* 0xDFC */ s32 field_0xDFC; /* JT_FLethalHit (86) */
    /* 0xE00 */ s32 *pnHealth; /* SetJtHealth stores into it; bevy_player_p18_gadget_refill points it into the save variables; bevy_player_p18_gadget_144268 reads it (field_0xDFC is the maximum) */
    u8 unknown_0xE04[0x1C];
    /* 0xE20 */ struct SO *ptargetZap; /* JTZAP::ptarget: ZapFinishReaction, ZapFinishFallRecovery */
    u8 unknown_0xE24[0x5C];
    /* 0xE80 */ s32 flashZap; /* JTZAP::flash: func_001A23C0, UpdateZapPost */
    /* 0xE84 */ f32 tZapPulseStart; /* JTZAP::tPulseStart: UpdateZapPost */
    /* 0xE88 */ f32 tZapFlash; /* JTZAP::tFlash: UpdateZapPost */
    /* 0xE8C */ f32 dtZapFlash; /* JTZAP::dtFlash: UpdateZapPost */
    u8 unknown_0xE90[0x6C];
    /* 0xEFC */ void *pasegaHandle; /* UpdateJt (16) releases it once gone; RetractAsegaHandle and ReleaseAsegaHandle take its address */
#else
    /* On a host the part is the JTZAP member zap (PvZap), and JT's names for its words share zap's storage: the struct below
       repeats JTZAP's member types in order, so each name lands on the JTZAP field its comment gives (checked after JT) */
    union {
        JTZAP zap;
        struct {
            struct JT *pjtZap;               /* JTZAP::pjt */
            s32 zapState;                    /* JTZAP::state: UpdateJt (16), func_00143C78 (85) */
            f32 tZapState;                   /* JTZAP::tState */
            s32 field_0xDFC;                 /* JTZAP::field_0xC: JT_FLethalHit (86) */
            s32 *pnHealth;                   /* JTZAP::phealth: SetJtHealth, bevy_player_p18_gadget_refill, bevy_player_p18_gadget_144268 */
            s32 cpointZap;                   /* JTZAP::cpoint: PostJtLoadZap */
            ZAPPOINT *apointZap;             /* JTZAP::apoint: PostJtLoadZap */
            const PMF *pcontinuationZap;     /* JTZAP::pcontinuation (retail 0xE0C, 8 unaligned bytes) */
            u8 unknown_0xE14[0xC];           /* JTZAP::unknown_0x24 */
            struct ZPD zpdZap;               /* JTZAP::zpd (retail 0xE20: ptargetZap is its first word) */
            s32 flashZap;                    /* JTZAP::flash */
            f32 tZapPulseStart;              /* JTZAP::tPulseStart */
            f32 tZapFlash;                   /* JTZAP::tFlash */
            f32 dtZapFlash;                  /* JTZAP::dtFlash */
            void *unknown_0xE90[0x1B];       /* JTZAP::aaseg, aasegBase and pasegHit */
            void *pasegaHandle;              /* JTZAP::pasegaHandle (retail 0xEFC): UpdateJt (16) releases it once gone; RetractAsegaHandle
                                                and ReleaseAsegaHandle take its address */
        };
    };
#endif
    /* The binoculars InitJt starts at 0xF00 (BINOC, bevy_player_p15_binoc_default_file.cpp: its own functions read or set these: certain) */
    /* 0xF00 */ struct JT *pjtBinoc; /* BINOC::pjt: bevy_player_p15_binoc_default stores its argument */
    /* 0xF04 */ s32 binocState; /* the state of the binoculars InitJt starts at 0xF00 (PvBinoc, state at +4): StopBinoc switches on it, UpdateBinoc;
                                UpdateBentleyBinoc; FJtCanStartBinoc (Sly slot 106) and RenderJt test 1 (in use) */
    u8 unknown_0xF08[0xC];
    /* 0xF14 */ struct ASEGA *pasegaHandle2; /* BINOC::pasega (UpdateBinoc waits until it is gone); RemoveJt retracts it (jtview.h): two readers */
    u8 unknown_0xF18[0x4];
    /* 0xF1C */ struct SO *field_0xF1C; /* NotifyMurrayCarried (Murray slot 87) sets it to the held object */
    /* 0xF20 */ s32 binocPhase; /* in the binoculars InitJt starts at 0xF00: FInvulnerableJt (76); BindTextBinocReadout */
    /* 0xF24 */ struct BINOC *pbinocHud; /* BINOCHUD::pbinoc: InitBinocHud (PvBinocHud) */
    /* 0xF28 */ s32 binocHudState; /* BINOCHUD::state: InitBinocHud sets -1, SetBinocHudState; FSeqnodeRecordDone tests 1 and -1 (two readers) */
    /* 0xF2C */ struct BLOT *pblotBinocA; /* BINOCHUD::pblotA: PostBinocHudLoad finds it */
    /* 0xF30 */ struct BLOT *pblotBinocB; /* BINOCHUD::pblotB: PostBinocHudLoad finds it */
    /* 0xF34 */ struct BLOT *pblotBinocCurrent; /* BINOCHUD::pblotCur: SetBinocHudBlot */
    /* 0xF38 */ struct GADGETLIST *pgadgetlist; /* BindTextReconString, BindTextReconTargetName: the list of gadgets whose names and string ids the menu shows */
    /* 0xF3C */ f32 field_0xF3C; /* BindTextBinocReadout, which reads binocPhase too; BINOC::fov (UpdateBinoc sets it) */
    /* 0xF40 */ void *psoBinoc; /* BINOC::so: StartBinoc stores it; PloFindMovieObject hands it on for a class 0x34 focus (two readers) */
    /* 0xF44 */ void *pblotBinoc; /* BINOC::blot: StartBinoc */
    u8 unknown_0xF48[0x8];
    /* The pipe state InitJt starts at 0xF50 (JTPIPE, new_19e110_19e950.cpp: the pipe part's own functions) */
    /* 0xF50 */ s32 field_0xF50; /* in the pipe state InitJt starts at 0xF50: func_00141588 (97); GetSlyCpdefi */
    /* 0xF54 */ s32 field_0xF54; /* func_00141588 (97); GetSlyCpdefi */
    /* 0xF58 */ f32 tPipeState; /* JTPIPE::tState */
    /* 0xF5C */ struct LO *field_0xF5C; /* InsertTargetCandidate excludes this object from the target list */
    /* 0xF60 */ f32 sPipe; /* the arc length along the pipe's curve (0xF5C, whose type the readers do not agree on): UpdateJmpBodyState
                              (StartJmpDirectionAseg_file) stores the jump's field_0x14 before SetMode(8); UpdateSeqnodeVjoy and FSeqnodeRecordDone
                              (AddJsgContext_file, PLAYERJT::sPipe) read it (name: c8, from those readers) */
    u8 unknown_0xF64[0x4];
    /* 0xF68 */ s32 fPipeReverse; /* JTPIPE::fReverse */
    /* 0xF6C */ s32 field_0xF6C; /* JTPIPE::uSpeedRecent */
    /* 0xF70 */ s32 stateExitPipe; /* JTPIPE::dirStick */
    u8 unknown_0xF74[0xC];
    /* 0xF80 */ QW posPipeFoot; /* JTPIPE::foot: InitJtPipe, SetJtPipeHandFoot, SetJtPipeState */
    /* 0xF90 */ QW posPipeHand; /* JTPIPE::hand: InitJtPipe, SetJtPipeHandFoot */
    u8 unknown_0xFA0[0x20];
    /* 0xFC0 */ struct ASEG *pasegPipeSlide; /* JTPIPE::pasegSlide: PostJtLoadPipe */
    /* 0xFC4 */ struct ASEG *pasegPipeEnter; /* JTPIPE::pasegEnter */
    /* 0xFC8 */ struct ASEG *pasegPipeExit; /* JTPIPE::pasegExit */
    /* 0xFCC */ struct ASEG *pasegPipeSpin; /* JTPIPE::pasegSpin */
    u8 unknown_0xFD0[0x30];
    /* 0x1000 */ s32 field_0x1000; /* InitMurray sets 4, InitBentley 2 */
    u8 unknown_0x1004[0xC];
    /* 0x1010 */ QW posOffset; /* SetJtPipeState (new_19e110_19e950, the pipe part's function) stores the pipe position minus the foot's;
                                  UpdateJmpBodyState (state 17) eases it toward zero with ApproachPointWithRamp (two readers; name: new_19e110_19e950's JTPOSOFFSET) */
    /* 0x1020 */ f32 field_0x1020; /* InitJt sets 100 */
    /* 0x1024 */ struct TN *ptn; /* SetAttachSubstate: the tunnel SetJtOverrideTn put the player in */
    /* 0x1028 */ struct SM *psm; /* SetJtJtcs: IsmsFindSmOptional */
    /* 0x102C */ struct SM *field_0x102C; /* SetBentleyState (state 9), SetMurrayState (state 16): the state machine that state plays */
    /* 0x1030 */ void *field_0x1030; /* JT_StartPose (which calls slot 88, so holds a JT); PresetJtAccelPipe reads a clock pointer at +0x14 and a float at +0x1C through its local JTWORLD, so the pointee's type is not settled */
    /* 0x1034 */ void *field_0x1034; /* JT_StartPose, UpdateJtStand */
    /* 0x1038 */ s32 field_0x1038; /* HandleSlyMessage (Sly slot 5) sets -1 in states 7 and 21: the player's own message handler */
    /* 0x103C */ f32 field_0x103C; /* InitJt sets 20 */
    /* 0x1040 */ s32 field_0x1040; /* InitBentley sets 0 */
    /* 0x1044 */ s32 fLook; /* SetSeqnodeLookTarget: set while the seqnode's look target steers it (guess: reader is certain JT, class 0x34 test) */
    /* 0x1048 */ f32 field_0x1048; /* InitJt sets 125; func_00141588 */
    /* 0x104C */ f32 zCpdefiGoal; /* the height GetJtCpdefi wants the camera at; func_00141588 returns it off a surface */
    /* 0x1050 */ f32 zCpdefi; /* GetJtCpdefi (JT slot 50): the height it last gave, which it smooths from */
    u8 unknown_0x1054[0xC];
    /* 0x1060 */ QW look; /* SetSeqnodeLookTarget */
    /* 0x1070 */ QW dir; /* SetSeqnodeLookTarget */
    /* 0x1080 */ f32 field_0x1080; /* GetMurrayCpdefi (Murray slot 50) */
    /* 0x1084 */ struct SEQNODE *pseqnode; /* UpdateJt (JT slot 16) passes it to UpdateSeqnodeVjoy when the goal stack is empty; bevy_player_p4_144068 tests it */
    /* 0x1088 */ struct GADGETSTATE *field_0x1088; /* SetMurrayLiftState (guess: one reader) */
    /* 0x108C */ void *field_0x108C; /* HandleJtMessage stores the data of message 4 here and clears it on message 5; SetBentleyState and func_00135EB0 (Bentley's slots) test it against 0 before blowing up a bomb or adding a safe point; AddAttachSafePoint reads it too */
    /* 0x1090 */ struct JTLOENTRY *aloentry; /* reader: PostJtLoad (slot 15) allocates it for the objects CploFindSwObjects returns */
    /* 0x1094 */ s32 cloentry;               /* reader: PostJtLoad, the count */
    /* 0x1098 */ f32 field_0x1098; /* InitMurray and InitBentley set -100 */
    /* 0x109C */ f32 field_0x109C; /* InitMurray and InitBentley set 100 */
    /* 0x10A0 */ f32 field_0x10A0; /* InitMurray and InitBentley set 50 */
    /* 0x10A4 */ f32 field_0x10A4; /* InitMurray and InitBentley set -10 */
    /* 0x10A8 */ f32 field_0x10A8; /* InitMurray and InitBentley set 250 */
    /* 0x10AC */ s32 field_0x10AC; /* InitMurray and InitBentley set 0 */
    /* 0x10B0 */ f32 field_0x10B0; /* InitMurray and InitBentley set 1 */
    /* 0x10B4 */ f32 field_0x10B4; /* InitMurray and InitBentley set 4500 */
    /* 0x10B8 */ void *field_0x10B8; /* PostBentleyLoad (Bentley slot 15) */
    /* 0x10BC */ struct XF *pxfHbsk; /* SetHbskHbsks (HBSK::pjt): the transform the object is parented to, pxfRoot when it is null */
    /* 0x10C0 */ void *pcplcy; /* SetAttachSubstate passes it to SetCmPolicy with the close camera policy */
    /* 0x10C4 */ void *hitfxParms; /* readers: func_001409E8 (hit-effect spawn probe), func_00140750 (passes it to PhitfxSpawn_156548); two agree */
    /* 0x10C8 */ s32 field_0x10C8; /* InitJt sets -1; UpdateSndMix */
    /* 0x10CC */ f32 field_0x10CC; /* func_00140750 (calls slot 98 on the object): eased toward 0 or 1 by the hit-effect probe func_001409E8 */
    /* 0x10D0 */ f32 field_0x10D0; /* func_00140750: eased by slot 98's result, spawns the hit effect at 1 */
    /* 0x10D4 */ f32 uFadeScale; /* RenderJt smooths it and scales the player's fade by it; InitJt sets 1 */
    /* 0x10D8 */ f32 uFadeScaleOther; /* the same, for RenderGlobset's second alpha */
    /* 0x10DC */ struct STEPGUARD *field_0x10DC; /* the focused guard: SetJtFocus (JT slot 95) stores pguardNear in it, GetGuardAlertOfJt compares it with
                                                  a STEPGUARD, ChooseJtCaneSwing and func_001431D0 take its goal stack, HandleSlyMessage passes it to
                                                  SpewGuardQueuedPrize (STEPGUARD *) and FindStepGoal (STEPGUARD *) */
    /* 0x10E0 */ s32 fFocusBusy; /* UpdateJtFocus (which calls slot 95, so holds a JT) */
    /* 0x10E4 */ s32 focusKind; /* InitJt sets -1; UpdateBinocHud */
    /* 0x10E8 */ struct STEPGUARD *pguardBest; /* SetJtFocus (JT slot 95) stores pguardBest in it */
    /* 0x10EC */ s32 focusMode; /* InitJt sets -1; UpdateBinocHud, UpdateSndMix */
    /* 0x10F0 */ s32 field_0x10F0; /* InitJt sets 1 */
    /* 0x10F4 */ struct LOOKAT *plookat; /* the look-at act InitJtLookRig makes; UpdateJtLookRig adds and removes it */
    /* 0x10F8 */ struct LO *ploLook; /* SetJtLookTarget sets it; func_001430C8 reads its world position (two readers) */
    /* 0x10FC */ s32 kindLook; /* SetJtLookTarget sets it; func_001430C8 switches on it */
    /* 0x1100 */ s32 fLookHold; /* SetJtLookTargetHeld sets 1, ReleaseJtLookHold (jtview.h) clears it (two readers; name: jtview.h) */
    /* 0x1104 */ s32 fLookFixed; /* UpdateJtLookRig: aim at the three angles below, not at ploLook */
    u8 unknown_0x1108[0x8];
    /* 0x1110 */ f32 radPanFixed; /* UpdateJtLookRig, as the next two */
    /* 0x1114 */ f32 radTiltFixed;
    /* 0x1118 */ f32 radRollFixed;
    u8 unknown_0x111C[0x4];
    /* 0x1120 */ LM lmPan;       /* SetJtLookLimits sets the three ranges; UpdateJtLookRig limits the angles to them */
    /* 0x1128 */ LM lmTilt;
    /* 0x1130 */ LM lmRoll;      /* the roll at the ends of the pan range */
    /* 0x1138 */ f32 dtGlanceMin; /* ScheduleJtGlance: how long a glance lasts, at least and at most; InitJt sets 1.5 and 2.5 */
    /* 0x113C */ f32 dtGlanceMax;
    /* 0x1140 */ f32 dtGlanceWaitMin; /* the same for the time between glances; InitJt sets 3 and 5 */
    /* 0x1144 */ f32 dtGlanceWaitMax;
    /* 0x1148 */ s32 fGlance; /* SetJtGlance sets it; ScheduleJtGlance picks the delay range by it; SetJtLookTarget sets it */
    /* 0x114C */ f32 tGlance; /* SetJtGlance sets T_GLANCE_NONE; ScheduleJtGlance sets the next time; SetJtLookTarget tests for it */
    /* 0x1150 */ MATRIX3Q matLookRest; /* InitJtLookRig: the look transform's rotation in the root's frame; UpdateJtLookRig */
    /* 0x1180 */ GADGETSLOT aslot[3]; /* LoadJtGadgetSlots (called by PostJtLoad, slot 15; calls slot 103) */
    /* 0x11A4 */ struct SO *psoLootCarry; /* SetLootState: the object a loot Jt carries hangs on */
    /* 0x11A8 */ struct LOOT *plootHeld; /* GiveJtLoot, DropJtLoot, DeliverJtLoot, Crfodb_OnGrab; level_loaded (class 52 objects) */
    /* 0x11AC */ s32 field_0x11AC; /* NNextSensorState: a guard's sensor does not see the player while it is set */
    /* The carry part InitJt starts at 0x11B0 (carrythrow.h CARRYTHROW, whose own functions read or set these: certain) */
    /* 0x11B0 */ struct JT *pjtCarryThrow; /* CARRYTHROW::pjtOwner: CarryThrow_Init stores its argument */
    /* 0x11B4 */ s32 field_0x11B4; /* in the carry state InitJt starts at 0x11B0: UseSlyGadget (Sly slot 100) */
    u8 unknown_0x11B8[0x8];
    /* 0x11C0 */ struct GADGETOBJ *pgadgetLeased; /* in the carry state InitJt starts at 0x11B0 (CARRYTHROW::pso, the carried object): UseSlyGadget
                                                    and UseBentleyGadget (slot 100 of Sly and Bentley) store the gadget object they leased (gadgetobj.h);
                                                    StartJtCarry stores the object it starts carrying */
    /* 0x11C4 */ f32 field_0x11C4; /* CARRYTHROW::radTurnHold: CarryThrow_Init sets 1 */
    /* 0x11C8 */ f32 field_0x11C8; /* CARRYTHROW::radAimMax: CarryThrow_Init sets 1 */
    /* 0x11CC */ f32 field_0x11CC; /* CARRYTHROW::lmReach.gMin: CarryThrow_Init sets 500 */
    /* 0x11D0 */ f32 field_0x11D0; /* CARRYTHROW::lmReach.gMax: CarryThrow_Init sets 1500 */
    /* 0x11D4 */ f32 field_0x11D4; /* CARRYTHROW::dtArcMax: CarryThrow_Init sets 1.5 */
    /* 0x11D8 */ f32 field_0x11D8; /* CARRYTHROW::svAim: CarryThrow_Init sets 1000 */
    u8 unknown_0x11DC[0x4];
    /* 0x11E0 */ QW omegaCarry; /* CARRYTHROW::omega: CarryThrow_Init sets (0, 0, 25), CarryThrow_Launch */
    u8 unknown_0x11F0[0x18];
    /* 0x1208 */ void *pasegblCarryHold; /* CARRYTHROW::pasegblHold: CarryThrow_EnsureBlends */
    u8 unknown_0x120C[0x3C];
    /* 0x1248 */ void *pasegblCarryAim; /* CARRYTHROW::pasegblAim: CarryThrow_EnsureBlends */
    u8 unknown_0x124C[0x20];
    /* 0x126C */ void *pasegblCarryThrow; /* CARRYTHROW::pasegblThrow: CarryThrow_EnsureBlends */
    /* 0x1270 */ QW vecCarryAim; /* CARRYTHROW::vecAim: CarryThrow_Init sets (1000, 0, 0) */
    /* 0x1280 */ QW vecCarryLaunch; /* CARRYTHROW::vecLaunch: CarryThrow_Init sets (42, -73, -50) */
    /* 0x1290 */ QW posCarryFrom; /* in the carry state InitJt starts at 0x11B0 (CARRYTHROW +0xE0): StartJtCarry stores the world position of
                                     the object the carried one is lifted from (one reader that calls JT slot 88, so the class is certain) */
    /* 0x12A0 */ QW velocityCarry; /* CARRYTHROW::velocity: CarryThrow_Launch */
    u8 unknown_0x12B0[0x2C];
    /* 0x12DC */ struct LO *ploCarryDisplay; /* CARRYTHROW::ploDisplay: CarryThrow_Launch removes it */
    u8 unknown_0x12E0[0x10];
    /* 0x12F0 */ s32 fGadgetsAllowed; /* InitJt sets 1; FAttachAllowsGadget, FJmpAllowsGadget test it */
    /* 0x12F4 */ s32 field_0x12F4; /* JT_RetainSmKinds (slot 83) counts up, JT_ReleaseSmKinds (84) down */
    /* 0x12F8 */ struct EMITTER *pemitterTarget; /* EmitTargetSparkles: the emitter whose blips it draws on the targets in reach */
    /* 0x12FC */ s32 *pnPower; /* SetJtPower, which reads nPowerMax next to it */
    /* 0x1300 */ s32 nPowerMax; /* InitJt sets 100; SetJtPower */
    /* 0x1304 */ f32 tPowerUse; /* the clock when a gadget last spent power or was refused for lack of it; InitJt sets -60 */
    /* 0x1308 */ f32 powerFraction; /* DrainJtPower accumulates the fraction of a power point; bevy_player_p18_gadget_refill clears it */
    /* 0x130C */ struct ASEG *field_0x130C; /* UseSlyGadget (Sly slot 100) */
    /* 0x1310 */ struct ASEGA *field_0x1310; /* bevy_player_input_from_pad_cm */
    /* 0x1314 */ s32 field_0x1314; /* bevy_player_input_from_pad_cm */
    /* 0x1318 */ s32 sidDefault; /* InitJt sets -1; BindTextCarriedName */
    f32 field_0x131C;    /* when FJtStuck last found the object stuck; SetJmpState and UpdateMurrayFlop */
};

#if defined(__mips__)
SLY2_SIZE_CHECK(GADGETSLOT, 0xC);
SLY2_OFFSET_CHECK(JT, field_0x434, 0x434);
SLY2_OFFSET_CHECK(JT, pnHealth, 0xE00);
SLY2_OFFSET_CHECK(JT, powerFraction, 0x1308);
SLY2_OFFSET_CHECK(JT, pgadgetLeased, 0x11C0);
SLY2_OFFSET_CHECK(JT, field_0x12F4, 0x12F4);
SLY2_OFFSET_CHECK(JT, field_0x9E4, 0x9E4);
SLY2_OFFSET_CHECK(JT, zCpdefi, 0x1050);
SLY2_OFFSET_CHECK(JT, pseqnode, 0x1084);
SLY2_OFFSET_CHECK(JT, field_0x108C, 0x108C);
SLY2_OFFSET_CHECK(JT, pguardBest, 0x10E8);
SLY2_OFFSET_CHECK(JT, ploLook, 0x10F8);
SLY2_OFFSET_CHECK(JT, kindLook, 0x10FC);
SLY2_OFFSET_CHECK(JT, fGlance, 0x1148);
SLY2_OFFSET_CHECK(JT, tGlance, 0x114C);
SLY2_SIZE_CHECK(JT, 0x1320);
SLY2_OFFSET_CHECK(JT, field_0x2C4, 0x2C4);
SLY2_OFFSET_CHECK(JT, jmpState, 0x2DC);
SLY2_OFFSET_CHECK(JT, field_0x3D8, 0x3D8);
SLY2_OFFSET_CHECK(JT, attachKind, 0x4C8);
SLY2_OFFSET_CHECK(JT, field_0x4CC, 0x4CC);
SLY2_OFFSET_CHECK(JT, apasegAttach, 0x514);
SLY2_OFFSET_CHECK(JT, pcarried, 0x9A0);
SLY2_OFFSET_CHECK(JT, field_0x9BC, 0x9BC);
SLY2_OFFSET_CHECK(JT, ptemplateTargetIndicator, 0x9C4);
SLY2_OFFSET_CHECK(JT, zapState, 0xDF4);
SLY2_OFFSET_CHECK(JT, field_0xDFC, 0xDFC);
SLY2_OFFSET_CHECK(JT, pasegaHandle, 0xEFC);
SLY2_OFFSET_CHECK(JT, binocState, 0xF04);
SLY2_OFFSET_CHECK(JT, binocPhase, 0xF20);
SLY2_OFFSET_CHECK(JT, field_0xF3C, 0xF3C);
SLY2_OFFSET_CHECK(JT, field_0xF50, 0xF50);
SLY2_OFFSET_CHECK(JT, field_0xF54, 0xF54);
SLY2_OFFSET_CHECK(JT, field_0x1000, 0x1000);
SLY2_OFFSET_CHECK(JT, field_0x1020, 0x1020);
SLY2_OFFSET_CHECK(JT, field_0x1030, 0x1030);
SLY2_OFFSET_CHECK(JT, field_0x1034, 0x1034);
SLY2_OFFSET_CHECK(JT, field_0x103C, 0x103C);
SLY2_OFFSET_CHECK(JT, field_0x1040, 0x1040);
SLY2_OFFSET_CHECK(JT, field_0x1048, 0x1048);
SLY2_OFFSET_CHECK(JT, zCpdefiGoal, 0x104C);
SLY2_OFFSET_CHECK(JT, field_0x1080, 0x1080);
SLY2_OFFSET_CHECK(JT, field_0x1088, 0x1088);
SLY2_OFFSET_CHECK(JT, field_0xF1C, 0xF1C);
SLY2_OFFSET_CHECK(JT, field_0x131C, 0x131C);
SLY2_OFFSET_CHECK(JT, field_0x1098, 0x1098);
SLY2_OFFSET_CHECK(JT, field_0x109C, 0x109C);
SLY2_OFFSET_CHECK(JT, field_0x10A0, 0x10A0);
SLY2_OFFSET_CHECK(JT, field_0x10A4, 0x10A4);
SLY2_OFFSET_CHECK(JT, field_0x10A8, 0x10A8);
SLY2_OFFSET_CHECK(JT, field_0x10AC, 0x10AC);
SLY2_OFFSET_CHECK(JT, field_0x10B0, 0x10B0);
SLY2_OFFSET_CHECK(JT, field_0x10B4, 0x10B4);
SLY2_OFFSET_CHECK(JT, field_0x10B8, 0x10B8);
SLY2_OFFSET_CHECK(JT, field_0x10C8, 0x10C8);
SLY2_OFFSET_CHECK(JT, uFadeScale, 0x10D4);
SLY2_OFFSET_CHECK(JT, uFadeScaleOther, 0x10D8);
SLY2_OFFSET_CHECK(JT, fFocusBusy, 0x10E0);
SLY2_OFFSET_CHECK(JT, focusKind, 0x10E4);
SLY2_OFFSET_CHECK(JT, focusMode, 0x10EC);
SLY2_OFFSET_CHECK(JT, field_0x10F0, 0x10F0);
SLY2_OFFSET_CHECK(JT, plookat, 0x10F4);
SLY2_OFFSET_CHECK(JT, fLookFixed, 0x1104);
SLY2_OFFSET_CHECK(JT, radPanFixed, 0x1110);
SLY2_OFFSET_CHECK(JT, lmPan, 0x1120);
SLY2_OFFSET_CHECK(JT, matLookRest, 0x1150);
SLY2_OFFSET_CHECK(JT, dtGlanceMin, 0x1138);
SLY2_OFFSET_CHECK(JT, dtGlanceMax, 0x113C);
SLY2_OFFSET_CHECK(JT, dtGlanceWaitMin, 0x1140);
SLY2_OFFSET_CHECK(JT, dtGlanceWaitMax, 0x1144);
SLY2_OFFSET_CHECK(JT, aslot, 0x1180);
SLY2_OFFSET_CHECK(JT, plootHeld, 0x11A8);
SLY2_OFFSET_CHECK(JT, field_0x11B4, 0x11B4);
SLY2_OFFSET_CHECK(JT, fGadgetsAllowed, 0x12F0);
SLY2_OFFSET_CHECK(JT, pnPower, 0x12FC);
SLY2_OFFSET_CHECK(JT, nPowerMax, 0x1300);
SLY2_OFFSET_CHECK(JT, tPowerUse, 0x1304);
SLY2_OFFSET_CHECK(JT, field_0x130C, 0x130C);
SLY2_OFFSET_CHECK(JT, sidDefault, 0x1318);
SLY2_OFFSET_CHECK(JT, field_0x10DC, 0x10DC);
SLY2_OFFSET_CHECK(JT, field_0x1310, 0x1310);
SLY2_OFFSET_CHECK(JT, field_0x1314, 0x1314);
SLY2_OFFSET_CHECK(JT, sPipe, 0xF60);
SLY2_OFFSET_CHECK(JT, posOffset, 0x1010);
SLY2_OFFSET_CHECK(JT, fLookHold, 0x1100);
SLY2_OFFSET_CHECK(JT, posCarryFrom, 0x1290);
SLY2_OFFSET_CHECK(JT, pjtJmp, 0x2C0);
SLY2_OFFSET_CHECK(JT, pasegaJmp, 0x2CC);
SLY2_OFFSET_CHECK(JT, field_0x2E8, 0x2E8);
SLY2_OFFSET_CHECK(JT, field_0x300, 0x300);
SLY2_OFFSET_CHECK(JT, pgeomJmpEdge, 0x388);
SLY2_OFFSET_CHECK(JT, apasegJmpA, 0x3E0);
SLY2_OFFSET_CHECK(JT, field_0x424, 0x424);
SLY2_OFFSET_CHECK(JT, pactvalJmp, 0x4B0);
SLY2_OFFSET_CHECK(JT, pjtAttach, 0x4C0);
SLY2_OFFSET_CHECK(JT, valueAttach, 0x4E0);
SLY2_OFFSET_CHECK(JT, ptnAttach, 0x528);
SLY2_OFFSET_CHECK(JT, vecBlendAttachA, 0x630);
SLY2_OFFSET_CHECK(JT, vecBlendAttachB, 0x8F0);
SLY2_OFFSET_CHECK(JT, pjtCarry, 0x900);
SLY2_OFFSET_CHECK(JT, ploCarryTarget, 0x984);
SLY2_OFFSET_CHECK(JT, stateCarry, 0x9A4);
SLY2_OFFSET_CHECK(JT, fAttachNoHold, 0x9C0);
SLY2_OFFSET_CHECK(JT, pjtPart9E0, 0x9E0);
SLY2_OFFSET_CHECK(JT, pjtZap, 0xDF0);
SLY2_OFFSET_CHECK(JT, tZapState, 0xDF8);
SLY2_OFFSET_CHECK(JT, ptargetZap, 0xE20);
SLY2_OFFSET_CHECK(JT, dtZapFlash, 0xE8C);
SLY2_OFFSET_CHECK(JT, pjtBinoc, 0xF00);
SLY2_OFFSET_CHECK(JT, pasegaHandle2, 0xF14);
SLY2_OFFSET_CHECK(JT, binocHudState, 0xF28);
SLY2_OFFSET_CHECK(JT, psoBinoc, 0xF40);
SLY2_OFFSET_CHECK(JT, tPipeState, 0xF58);
SLY2_OFFSET_CHECK(JT, posPipeFoot, 0xF80);
SLY2_OFFSET_CHECK(JT, pasegPipeSpin, 0xFCC);
SLY2_OFFSET_CHECK(JT, pjtCarryThrow, 0x11B0);
SLY2_OFFSET_CHECK(JT, omegaCarry, 0x11E0);
SLY2_OFFSET_CHECK(JT, pasegblCarryThrow, 0x126C);
SLY2_OFFSET_CHECK(JT, velocityCarry, 0x12A0);
SLY2_OFFSET_CHECK(JT, ploCarryDisplay, 0x12DC);
#else
/* A host checks that each of JT's names for the zap part's words is the JTZAP field it stands for (JT is not standard-layout, so
   offsetof warns; the offsets are still the compiler's own) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#define SLY2_JT_ZAP_CHECK(name, field) \
    typedef char check_JT_zap_##name[(__builtin_offsetof(JT, name) == __builtin_offsetof(JT, zap) + __builtin_offsetof(JTZAP, field)) ? 1 : -1]
SLY2_JT_ZAP_CHECK(pjtZap, pjt);
SLY2_JT_ZAP_CHECK(zapState, state);
SLY2_JT_ZAP_CHECK(tZapState, tState);
SLY2_JT_ZAP_CHECK(field_0xDFC, field_0xC);
SLY2_JT_ZAP_CHECK(pnHealth, phealth);
SLY2_JT_ZAP_CHECK(cpointZap, cpoint);
SLY2_JT_ZAP_CHECK(apointZap, apoint);
SLY2_JT_ZAP_CHECK(pcontinuationZap, pcontinuation);
SLY2_JT_ZAP_CHECK(zpdZap, zpd);
SLY2_JT_ZAP_CHECK(zpdZap, ptarget);
SLY2_JT_ZAP_CHECK(flashZap, flash);
SLY2_JT_ZAP_CHECK(tZapPulseStart, tPulseStart);
SLY2_JT_ZAP_CHECK(tZapFlash, tFlash);
SLY2_JT_ZAP_CHECK(dtZapFlash, dtFlash);
SLY2_JT_ZAP_CHECK(unknown_0xE90, aaseg);
SLY2_JT_ZAP_CHECK(pasegaHandle, pasegaHandle);
typedef char check_JT_zap_size[(sizeof(((JT *)0)->zap) == __builtin_offsetof(JTZAP, pasegaHandle) + sizeof(void *)) ? 1 : -1];
#undef SLY2_JT_ZAP_CHECK
#pragma GCC diagnostic pop
#endif

#define T_GLANCE_NONE 3.4028235e38f /* JT::tGlance while no next glance is due */

/* what UpdateJtLootSave is called for */
#define LOOTSAVE_SWAP 0
#define LOOTSAVE_DELIVER 1
#define LOOTSAVE_DROP 2

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void JT_EndPose(JT *pjt);
void SetJtGadgetSlotState(JT *jt, GADGETSLOT *slot, int state);
}

void PresetJtAccelPipe(JT *pipeJt);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct ACTADJ;
struct CRFODB;
struct LO;
struct SAVEPATH;
struct XMG;

extern "C" {
int FJtInFocusRange(JT *jt, int fWide);
int FJtLandsWithin(JT *pjt, float dt);
int FJtStuck(JT *pjt, float *ptStuck, float tState);
int FMatchJtXmg(JT *pjt, XMG *pxmg, ACTADJ *padj);
void InitJtLookRig(JT *self, int oid);
void ScheduleJtGlance(JT *pjt);
void UpdateJtLootSave(JT *self, int mode, CRFODB *pcrfodb);
int FCanJtThrowCarry(JT *pjt);
void SetJtGlance(JT *pjt, int fGlance);
int func_001430C8(JT *pjt);
SAVEPATH *SaveJtBootyLoot(JT *self, int idLoot);
void RetractGuardScript(void *self, LO *plo);
void func_0018E1E0(JT *jt);
}
#endif

#endif
