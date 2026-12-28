/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BASIC and LO, the roots of the game's object classes.

   Retail's class table (0x2BAAE8, config/recovered/class_diff.tsv) gives each class its parent, size and vtable: class 0
   (0x10 bytes) is the root, class 2 (0x50 bytes, 48 slots) is LO. The vtable pointer sits after the own fields of the first
   class that declares a virtual, and is read at 0xC: so BASIC has 0xC bytes of fields and declares the first virtuals. Class
   155, the other branch from the root, shares slots 1, 2, 4 and 5 with LO and overrides 3 and 6, so slots 1 to 6 are BASIC's. A
   vtable entry is 8 bytes (delta, index, function); slot n sits at 8 * n, after the type-info entry, so the virtuals are
   declared here in slot order and their order must not change.

   A virtual is named after the function retail puts in its slot (the base class's, then the first override with a name),
   without the class in the name; Slot<n> where none has a name yet. A signature is written only where a caller shows it; the
   others are `void ()` placeholders.

   A field is here when a function reads it at that offset, and no function reads the offset as another type. One reader is
   enough when it is a method of the class (its vtable holds it) or the class is otherwise certain; two are needed when the
   class of the object is only a guess from a local struct's name. The readers are listed. C++ only. */
#ifndef SLY2_LO_H
#define SLY2_LO_H
#ifndef __cplusplus
#error "lo.h declares C++ classes"
#endif
#include "types.h"

struct SO;
struct CLASSINFO;
struct RO;
struct SCOPE;
#include "grfentry.h"
struct CFrame;
class BufferedStream;

/* Off MIPS a virtual that no host class overrides still needs a body, or the class's vtable cannot be emitted: it traps (an unimplemented slot is a
   crash with the function's name in the backtrace, not a link error). The MIPS build declares them as before. */
#ifdef __mips__
#define SLY2_HOST_TRAP ;
#else
#define SLY2_HOST_TRAP { __builtin_trap(); }
#endif

struct BASIC {
    /* 0x0 */ struct CFrame *pframe;    /* the object's frame pointer (a CFramePtr): ApplyAseg copies it from the ASEG to its ASEGA
                                          (CFramePtr_Assign), Asega_Release clears it, PostLoLoad (LO slot 15) asks it for binding 1 */
    /* 0x4 */ struct CSidebag *psidebag; /* reader: RefGetOption (0x200BA0) calls its FFindBinding; RefSetOption, RefAddOption and
                                            RefEnsureOption (retail names P5BASIC) pass it to the CSidebag binding functions */
    /* 0x8 */ struct SUBSCRIBER *psubFirst; /* the objects subscribed to this one, a list of SUBSCRIBER (defined where used): SubscribeLoObject, UnsubscribeLoObject, Basic_FreeSubscribers (three readers, one per function of OnLoAdd_file.cpp) */
    /* 0xC: the vtable pointer */
    virtual void OnAdd() SLY2_HOST_TRAP               /*  1: OnLoAdd */
    virtual void Slot2() SLY2_HOST_TRAP               /*  2: func_00132B08 */
    virtual void HandleSpliceEvent(int event, int argument0, int argument1, sptr argument2, sptr argument3) SLY2_HOST_TRAP /*  3: HandleLoSpliceEvent (LO); SetHbskHbsks passes five words */
    virtual void PostMessage(int msgid, void *pv) SLY2_HOST_TRAP /*  4: PostLoMessage (LO *, int, void *); UpdateWater passes a message id and its data */
    virtual void HandleMessage(int msgid, void *pv) SLY2_HOST_TRAP       /*  5: HandleLoMessage; ReleaseEffect passes 8 and the RIP */
    virtual struct CLASSINFO *Slot6() SLY2_HOST_TRAP  /*  6: PclassinfoLo (LO), PclassinfoSo (SO); PeopidFind returns its result (cid at +4) */
};

/* A search scope, 0x28 bytes: AllocSwBuffers allocates the world's default (SW::pscopeDefault) at that size, sets the clone id and the object id to -1 and initialises a list at 0x18; an LO points at its own (LO::pscope), which PloFindSwObject takes in its place. */
struct SCOPE {
    /* 0x0 */ s32 cloneid;             /* AllocSwBuffers sets it to -1 on the world's default scope */
    /* 0x4 */ struct SCOPE *pscopeParent; /* the clone path's parent scope: func_001A6260, FLoHasOid (walk it), CLo_Clone, PcnodeFindOrAddClonePath */
    /* 0x8 */ s32 oid;                 /* AllocSwBuffers sets it to -1; FLoHasOid compares it with an object id */
    /* 0xC */ struct SCOPE *pscopeNextOid; /* the next scope in its chain of the world's second oid table (SW::field_0x1838,
                                          InitSl ibSle 0xC in Sw_Construct): CploFindSwObjects walks it; CLo_Clone clears it
                                          (ClearSle) on a copied scope before appending it there */
    /* 0x10 */ struct LO *plo;         /* the object the scope belongs to: func_001A6260, FLoHasOid, CLo_Clone (all stop when it differs) */
    /* 0x14 */ struct SCOPE *pscopeNextSibling; /* the next child of pscopeParent: the link of sl (InitSl ibSle 0x14 in
                                          AllocSwBuffers and PcnodeFindOrAddClonePath, which walks it); CLo_Clone clears it */
    /* 0x18 */ u8 sl[0xC];             /* a list (sl.h's SL, not included here: several sources declare their own) that
                                          AllocSwBuffers starts with InitSl (item size 0x14) */
    /* 0x24 */ s32 field_0x24;         /* InitCloneSets sets it to 1 on each clone's scope */
};

/* Follows the path of clone ids down from pscopeParent as far as it exists, adds the missing scopes and returns the last one. */
extern "C" struct SCOPE *PcnodeFindOrAddClonePath(struct SCOPE *pscopeParent, int count, const int *acloneid);

/* LO::grfo bits */
#define LO_GRFO_REMOVED (1UL << 56)      /* RemoveLo sets it, AddLo clears it */
#define LO_GRFO_IN_HIERARCHY (1UL << 60) /* AddLoHierarchy sets it, RemoveLoHierarchy clears it */

/* when a root object is among the world's active ones: LO::grfo bits 52 to 55 (UpdateSwActiveRoots, UpdateSwLoActive) */
enum LOACTIVE {
    LOACTIVE_NearCamera = 0,
    LOACTIVE_Always = 1,
    LOACTIVE_Never = 2,
    LOACTIVE_NearFocus = 3
};
#define LO_ACTIVE_KIND(grfo) ((s64)((grfo) << 8) >> 60)

struct LO : BASIC {
    virtual void Init() SLY2_HOST_TRAP                /*  7: InitLo, InitSo */
    virtual void Add() SLY2_HOST_TRAP                 /*  8: AddLo; InstantiateClone calls it without arguments */
    virtual void Remove() SLY2_HOST_TRAP              /*  9: RemoveLo; called without arguments (UpdateSo, InitFragile) */
    virtual void SetParent(struct LO *ploParent, void *pv, int grf) SLY2_HOST_TRAP /* 10: SetLoParent, SetSoParent; Carry_PutDown and
                                           Carry_Attach pass a pointer second */
    virtual void AddHierarchy() SLY2_HOST_TRAP        /* 11: AddLoHierarchy, AddSoLoHierarchy */
    virtual void RemoveHierarchy() SLY2_HOST_TRAP     /* 12: RemoveLoHierarchy */
    virtual void Slot13(struct LO *plo, struct SO *psoOldParent) SLY2_HOST_TRAP /* 13: UpdateLoRoot; SetLoParent passes the object and its old parent */
    virtual void LoadFromBrx(BufferedStream *pbis) SLY2_HOST_TRAP /* 14: LoadLoFromBrx, CSo_LoadFromBrx; LoadSwObjectsFromBrx passes the stream */
    virtual void PostLoad() SLY2_HOST_TRAP            /* 15: PostLoLoad, PostSoLoad */
    virtual void Update() SLY2_HOST_TRAP              /* 16: UpdateLo, UpdateSo */
    virtual void ProjectTransform() SLY2_HOST_TRAP    /* 17: func_001A5E80, ProjectSoTransform */
    virtual void UpdateXfWorldHierarchy() SLY2_HOST_TRAP /* 18: func_0022FBD8, UpdateAloXfWorldHierarchy; called without arguments (TranslateSoToPos) */
    virtual void Slot19() SLY2_HOST_TRAP
    virtual void Slot20(void *pcm, float uAlpha, float uAlphaOther, struct RO *pro) SLY2_HOST_TRAP /* 20: called on each child by RenderSoAll (render) */
    virtual void Slot21(int arg) SLY2_HOST_TRAP /* 21: called by NotifyMurrayCarried on the carried object, with 0 (take) or 1 (let go) */
    virtual void RemoveAloHierarchy() SLY2_HOST_TRAP  /* 22: RemoveAloHierarchy */
    virtual void Slot23() SLY2_HOST_TRAP
    virtual void Slot24() SLY2_HOST_TRAP
    virtual void SetCloneId(u32 cloneid, int grf) SLY2_HOST_TRAP /* 25: LO_SetCloneId, ALO_SetCloneId (SO); InstantiateClone and
                                           InitCloneSets pass MakeCloneId's result and 1 */
    virtual void Slot26(void *pv) SLY2_HOST_TRAP      /* 26: SetLoGrfzonFromLo, SO_OnPoolClaim (SO); SO_OnPoolClaim calls it on each child */
    virtual void Slot27(void *pv) SLY2_HOST_TRAP      /* 27: func_001CB5C8, SO_OnPoolRelease (SO); SO_OnPoolRelease calls it on each child */
    virtual int CReturnZero(struct LO ***papalo) SLY2_HOST_TRAP /* 28: CReturnZeroLo returns 0 (no children); AddLo, RemoveLo and SetLoParent pass the
                                           address of a child array pointer and loop over the returned count */
    virtual void TranslateToPos(QW pos) SLY2_HOST_TRAP /* 29: TranslateSoToPos (SO); StartSlotSo passes a quadword */
    virtual void Slot30(void *pv) SLY2_HOST_TRAP
    virtual struct MATRIX4 *PmatWorld() SLY2_HOST_TRAP /* 31: LO_PmatWorld, PmatWorldSo; Carry_Attach copies four quadwords from it */
    virtual void *Slot32(void *pmat) SLY2_HOST_TRAP   /* 32: PxfLoIdentity, func_001F3FB0; Carry_PutDown passes a matrix buffer, keeps the result as an XF */
    virtual QW GetVelocityVec() SLY2_HOST_TRAP        /* 33: GetSoVelocityVec (SO); MatchSoOtherObject, AbsorbSoImpactWkr keep the quadword */
    virtual QW Slot34() SLY2_HOST_TRAP                /* 34: MatchSoOtherObject */
    virtual void Slot35(QW vec) SLY2_HOST_TRAP        /* 35: MatchSoOtherObject passes slot 33's result */
    virtual void Slot36(QW vec) SLY2_HOST_TRAP        /* 36: MatchSoOtherObject passes slot 34's result */
    virtual void Slot37(void *pmat) SLY2_HOST_TRAP    /* 37: func_001A6450, TransformSoByMatrix (SO); InstantiateClone passes the clone's matrix */
    virtual void SetPosMatFromLo(struct LO *plo) SLY2_HOST_TRAP     /* 38: SetLoPosMatFromLo */
    virtual void SetPosMatFromXf(struct XF *pxf) SLY2_HOST_TRAP /* 39: SetLoPosMatFromXf; SpewPrizes passes the transform the prize appears at */
    virtual void CloneVirtual(struct LO *ploSource) SLY2_HOST_TRAP /* 40: CloneLoVirtual; PloCloneLo passes the object it clones (signature from that caller) */
    virtual void Slot41(struct SO *psoSource) SLY2_HOST_TRAP /* 41: CloneAloHierarchy passes the source object (an SO) */
    virtual void Slot42(float value) SLY2_HOST_TRAP   /* 42: SetSoRadius (SO) stores it in field_0x38 and passes it to each child's slot 42 */
    virtual unsigned FReturnFalse(int ipart) SLY2_HOST_TRAP /* 43: FReturnFalseLo; FindAsegPartTarget passes a part index and keeps the unsigned the ALO override returns */
    virtual void Slot44(int ipart) SLY2_HOST_TRAP     /* 44: ApplyAseg calls it on each part's object with the part index */
    virtual void Slot45(int ipart) SLY2_HOST_TRAP     /* 45: RetractAsega calls it on each part link's object with the part index (the same word ApplyAseg passed to slot 44) */
    virtual void Slot46(int grf) SLY2_HOST_TRAP       /* 46: SetLoGrfzon passes its grf (the zone bits it then ors into each parent) */
    virtual void SetGrfField(u32 grf) SLY2_HOST_TRAP  /* 47: SetLoGrfField; SetSoGrfField passes a mask to each child */
    virtual void ClearGrfField(u32 grf) SLY2_HOST_TRAP /* 48: ClearLoGrfField; ClearSoGrfField passes a mask to each child */

    /* 0x10 */ struct SO *psoParent;   /* InitSo, FFilterSensorSight (followed up to the root) */
    /* 0x14 */ union {
        sptr proot;                 /* pointer-wide on a host (sptr is s32 on MIPS): the word is a root slot's address. FFilterSensorSight (compared as an id), PoxaAllocSw (a list entry) */
        void *prootEntry;           /* the same word as a root slot: ClonePool_RemoveLoGrfEntry looks it up in the root list */
    };
    /* 0x18 */ s32 oid; /* the object id: FLoHasOid, PostMurrayLoad (Murray slot 15) and others */
    /* 0x1C */ struct LO *ploNextOid;  /* the next object of the same oid hash chain: the link of SW::aslOid's lists (Sw_Construct's
                                       InitSl ibSle 0x1C); CploFindSwObjects walks them */
    /* 0x20 */ struct LO *ploNextCid;  /* the next object of the same class id: the link of SW::aslCid's lists (Sw_Construct's InitSl
                                       ibSle 0x20); func_002102A0 walks them */
    /* 0x24 */ struct LO *ploNext;     /* the next child of the same parent: SO_OnPoolClaim, SO_OnPoolRelease, RenderSoAll. The parent's
                                       list has ibDle 0x24 (InitSo): the link is a DLE, its prev is the low half of grfo (0x28), declared only on a host
                                       (ploPrevSibling), as retail reads grfo there as 64 bits (ld 0x28 in RecalcSoLocked, CpmagnetFindSwCollectors) */
#ifndef __mips__
    /* Host only: the DLE's `prev` word. Retail's is the 4 bytes at 0x28 (RemoveDlEntry stores prev at ibDle + 4 and clears it),
       the low half of grfo, which no code reads (every grfo field sits at bit 40 or above). A host's pointers are wider, so
       prev needs a word of its own right after ploNext (a DLE is two pointers); LO_DLE_SIBLING_OFFSET names where it starts. */
    struct LO *ploPrevSibling;
#endif
    /* 0x28 */ union {
        u64 grfo;                      /* RecalcSoLocked, CpmagnetFindSwCollectors, UpdateRip */
        struct {
            u8 unknown_0x28[0x4];
            /* 0x2C */ s8 depth;       /* the search depth CploFindSwObjects marks on the context and its parents, and clears after: MatchSwObject reads it */
            /* 0x2D */ u8 grfzon;      /* bits 40 to 47 of grfo, read and written as a byte: the zones the object belongs to.
                                          SetLoGrfzon ors its grf into each parent's, LO_SetGrfzon and SetAloGrfzon store it,
                                          InitLo sets 0xFF, SetLoGrfzonFromLo and UpdateSwActiveRoots read it. Byte 5 of the u64 is bits
                                          40 to 47 on a little-endian machine (the EE, and the port's hosts) */
            u8 unknown_0x2E[0x2];
        } grfoBytes;
    };
    /* 0x30 */ f32 tUpdate;            /* UpdateLo (slot 16) runs HandleSpliceEvent 1 once the clock has passed it */
    /* 0x34 */ struct DCB *pdcb;       /* the object's callback table (PdcbAllocSw's result): FlushLoDeferredCallbacks runs its pfn(plo, pv). DCB is declared by its users */
    /* 0x38 */ f32 radius;             /* the object's bounding radius: 1e10 until PostLoLoad's subclasses (PostCrvLoad, Pipe_PostLoLoad, AttachCrv_PostLoad)
                                       replace it with SRadiusCrv plus a margin; FRenderRipPosMat reads it; SetSoRadius (SO slot 42) sets it to its argument
                                       and compares it with each child's. Was field_0x38 (source:rogue-byte radius-by-readers) */
    /* 0x3C */ struct SCOPE *pscope;   /* what PloFindSwObject searches when this object is the context: RefOpFindObject,
                                       func_001241E8, func_00124578, RefOpFindNearestObject; InitCloneSets sets its 0x24 */
    /* 0x40: flags until AddSwGrfEntry enters the object in the world's table (include/sw.h), then its entry, which keeps the
       flags; AddSwGrfEntry tests bit 0x40 first and repoints it when it compacts the table. SolveSw and RenderSw call
       LO slots on the entries' objects, so the object is an LO. */
    union {
        u32 grfSw;
        struct GRFENTRY *pgrfentry;
    };
    u8 unknown_0x44[0xC];
};

/* The ibDle of every list that links LOs through ploNext (InitSo's dlChild, Sw_Construct's field_0x10): retail's 0x24, a host's offset. */
#ifdef __mips__
#define LO_DLE_SIBLING_OFFSET 0x24
#else
#define LO_DLE_SIBLING_OFFSET ((int)__builtin_offsetof(struct LO, ploNext))
#endif

/* Retail's layout, checked by the PS2 build: a field or a size that moves fails to compile. */
#if defined(__mips__)
#define SLY2_OFFSET_CHECK(type, field, offset) \
    typedef char check_##type##_##field[((unsigned int)&((type *)0)->field == (offset)) ? 1 : -1]
#define SLY2_SIZE_CHECK(type, size) typedef char check_##type##_size[(sizeof(type) == (size)) ? 1 : -1]
SLY2_SIZE_CHECK(BASIC, 0x10);
SLY2_SIZE_CHECK(LO, 0x50);
SLY2_OFFSET_CHECK(BASIC, pframe, 0x0);
SLY2_OFFSET_CHECK(BASIC, psidebag, 0x4);
SLY2_OFFSET_CHECK(BASIC, psubFirst, 0x8);
SLY2_OFFSET_CHECK(LO, psoParent, 0x10);
SLY2_OFFSET_CHECK(LO, proot, 0x14);
SLY2_OFFSET_CHECK(LO, pdcb, 0x34);
SLY2_OFFSET_CHECK(LO, oid, 0x18);
SLY2_OFFSET_CHECK(LO, ploNextOid, 0x1C);
SLY2_OFFSET_CHECK(LO, ploNextCid, 0x20);
SLY2_OFFSET_CHECK(LO, ploNext, 0x24);
SLY2_OFFSET_CHECK(LO, tUpdate, 0x30);
SLY2_OFFSET_CHECK(LO, grfo, 0x28);
typedef char check_LO_grfzon[((unsigned int)&((LO *)0)->grfoBytes.grfzon == 0x2D) ? 1 : -1];
SLY2_OFFSET_CHECK(LO, pscope, 0x3C);
SLY2_OFFSET_CHECK(LO, pgrfentry, 0x40);
SLY2_SIZE_CHECK(SCOPE, 0x28);
SLY2_OFFSET_CHECK(SCOPE, pscopeNextOid, 0xC);
SLY2_OFFSET_CHECK(SCOPE, pscopeNextSibling, 0x14);
SLY2_OFFSET_CHECK(SCOPE, sl, 0x18);
#else
/* A host build (no __mips__) cannot check retail's layout: the checks of every header expand to a repeatable declaration. */
#define SLY2_OFFSET_CHECK(type, field, offset) extern int sly2_layout_check_skipped
#define SLY2_SIZE_CHECK(type, size) extern int sly2_layout_check_skipped
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void EnsureLoRoot(LO *plo);
void ApplyWarp(LO *plo);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void Basic_FreeSubscribers(BASIC *basic);
void SetLoGrfzon(LO *plo, int grf);
void FreeLoRoot(LO *lo);
void UnlinkLo(LO *lo);
void OrientLoAlongSegment(LO *plo, QW posA, QW posB, float width, float g);
}
#endif

#endif
