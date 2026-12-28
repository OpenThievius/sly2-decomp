/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SO, the solid object: class 48 of retail's class table, 0x150 bytes, 75 vtable slots, derived from LO (include/lo.h, which
   explains the rules: slot order, names, signatures, which readers a field needs). C++ only. */
#ifndef SLY2_SO_H
#define SLY2_SO_H
#include "lo.h"
#include "dl.h"
#include "globset.h"

struct XF;
struct PHYS;
struct OXA;
struct GEOM;
struct RO;

#define CID_SO 0x30 /* SO's class in the class table (FIsBasicDerivedFrom) */
#define SO_CINTERACT 0x1A /* how many take bits SO::ainteract has a byte for */

struct SO : LO {
    virtual void Slot49(int value);     /* 49: func_0010DAF0 passes -1 */
    virtual void GetCpdefi(struct CPDEFI *pcpdefi); /* 50: GetSoCpdefi; GetCmCpdefi, GetJtCpdefi pass the CPDEFI to fill (no override reads $f12) */
    virtual void *PxfFromRef(int id);   /* 51: PxfFromAloRef; CSo_LoadFromBrx passes a shape id and keeps the result */
    virtual void Slot52(struct SO *psoBase, void *ppv); /* 52: CloneGlobset (0x16EA80: GLOBENTRY::pxf, the 0x50-byte records) and
                                        CSo_Clone (0x1F6068: pxfLinear, pxfAngular, pxfRoot) call it on the clone with the template and
                                        the address of a pointer to carry over; retail sets $a1 and $a2 at both */
    virtual struct OXA *PoxaAlloc();    /* 53: PoxaAllocSo; RecalcSoLocked keeps the result */
    virtual void Slot54(void *pso);     /* 54: func_001F5988; DiscardSoXps passes another SO or 0 */
    virtual void Slot55(void *pxp, int ixpd); /* 55: AdjustStepNewXp (STEP); PxpAdd calls it on the object of each side of a new contact pair, with the pair and the side's index (as RecalcSwXpMovement calls 56 and 57) */
    virtual void Slot56(void *pxp, int ixpd); /* 56: RecalcSwXpMovement calls it on the object of each side of a contact pair, with the pair and the side's index */
    virtual void Slot57(void *pxp, int ixpd); /* 57: RecalcSwXpMovement, after Slot56 has run on both sides: the same arguments */
    virtual void Slot58();              /* 58: QueueSoContactCallback */
    virtual void Slot59();
    virtual void Slot60(struct GEOM *pgeom, int cbsp, void *absp, void *pbspLast, void *ptarget); /* 60: func_001F5990; MarkSoCustomContacts */
    virtual int FIgnoreIntersection(struct SO *psoOther); /* 61: FIgnoreSoIntersection; FPoxaPairInteracts */
    virtual int FIsLocked();            /* 62: FIsSoLocked; NGuardIgnoreIntersection, AddSoGeomToOxa, RemoveSoGeomFromOxa */
    virtual int Slot63();               /* 63: CSo_LoadFromBrx keeps an int (the number of extra records); CSo_Clone adds it to cgeom */
    virtual void Slot64();              /* 64: InitSoPhysDefaults */
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68(struct DZ *pdz, struct DZCONTACT *pcontact, s32 grf, int ixpd); /* 68: FillDzgDz calls it on each side of the new row's contact */
    virtual void Slot69(void *paside, QW pos, QW *pvelocity); /* 69: FillDzgDz passes a contact's side and point, and reads the result back */
    virtual void Slot70();              /* 70: called without arguments (ProjectSoTransform) */
    virtual void Slot71(struct XA *pxa); /* 71: UpdateSoDriven calls it on each XA's water, with the XA */
    virtual void Slot72(void *pwater, float dt); /* 72: AddWaterExternalAccelerations */
    virtual int Slot73(QW pos);         /* 73: UpdateRip */
    virtual void Slot74();              /* 74: AbsorbSoContactWkrs; AbsorbSoImpactWkr calls it without arguments */
    virtual int FAbsorbWkr(void *pzpd);  /* 75: FAbsorbSoWkr (SO, a ZPD); ZapTakeDamage passes the object's ZPD */

    /* 0x50 */ s32 cxf;        /* reader: SetSoParent (self and its parent) */
    /* 0x54 */ struct XF *axf; /* readers: SetSoParent (an array of 0x100-byte items: XF's size), TransformSoByMatrix (SO slot 37: multiplies its mat, sets generation) */
    /* 0x58 */ struct XF *pxfLinear;   /* Carry_Attach, ProjectSoTransform, SolveSwGroups, Carry_PutDown */
    /* 0x5C */ struct XF *pxfAngular;  /* the same functions */
    /* 0x60 */ struct XF *pxfRoot;     /* GetSoCpdefi, SetSoVelocityLocal, SetSoAngularVelocityLocal */
    /* 0x64 */ DL dlChild;             /* InitSo: InitDl(&dlChild, 0x24); SO_OnPoolClaim, SO_OnPoolRelease, RenderSoAll walk it */
    /* 0x70 */ struct LO *ploChildEnd; /* AddSoLoHierarchy (slot 11 of SO) walks dlChild until it meets this */
    u8 unknown_0x74[0xC];
    /* 0x80 */ GLOBSET globset;        /* include/globset.h: SO's constructor builds it (GLOBSET::GLOBSET, factory.h NEWSO); RenderSoAll,
                                       CSo_LoadFromBrx and func_001CD9E0 pass its address, its members' readers are listed there */
    /* 0xD0 */ u64 field_0xD0;        /* readers: func_001F2768 (sets bit 34 from a flag), func_001F2758 (reads it); past the known part of
                                       GLOBSET, which may reach this far (globset.h) */
    u8 unknown_0xD8[0x4];
    /* 0xDC */ struct FRAGMENTNODE *pfragmentFirst; /* PostFragileLoad walks the list */
    /* 0xE0 */ s32 cgeom;              /* ProjectSoTransform, RemoveSoGeomFromOxa (elements of 0xB0 bytes) */
    /* 0xE4 */ struct GEOM *ageom;     /* the same functions, PpartFindAlo, SetSoImpactKind (as PART) */
    /* 0xE8 */ struct PHYS *pphys;     /* include/phys.h; FIsSoLocked, ProjectSoTransform, TranslateSoToPos, UpdateSo and others */
    /* 0xEC */ struct OXA *poxa;       /* GetSoNoXpsAll, FFilterSensorSight, RecalcSoLocked and others; AbsorbSoContactWkrs and
                                       AbsorbSoImpactWkr read the same object (+0x6C) as PHYS */
    /* 0xF0 */ QW dposPending;     /* ApplySoPendingDisplacement (slot 67 of the classes that have it): added to pxfLinear's position, then cleared */
    /* 0x100 */ QW drotPending;    /* the same: a rotation vector (axis times radians), applied to pxfAngular's matrix, then cleared */
    /* 0x110 */ u8 ainteract[SO_CINTERACT]; /* GrficFromAlo (reads one byte per take bit), SetAloInteract (writes it): two readers agree */
    u8 unknown_0x12A[0x2];
    /* 0x12C */ f32 uFade;             /* UpdateSo, InitFragile */
    /* 0x130 */ f32 duFade;            /* the same functions */
    /* 0x134 */ struct RO *field_0x134; /* reader: RenderSoAll (a 0x30-byte render options block, copied when the caller passes none) */
    /* 0x138 */ struct XA *pxaFirst;   /* the list of XA records driving this object (XA::pxaNextSo): AddSoXa, RemoveSoXa, UpdateSoDriven */
    /* 0x13C */ f32 field_0x13C;       /* InitSo (from a constant) */
    /* 0x140 */ s32 field_0x140;       /* InitSo (-1) */
    /* 0x144 */ struct RTE *prte;       /* its render tree entry: AddAloToRenderTree, RemoveAloFromRenderTree */
    union {
        /* 0x148 */ u64 grfso;         /* ZapContinue, ExtractUniqueSosFromGeoms, UpdateSwXaList and others */
        s8 bGrfso[8];               /* InitSo stores its first two bytes on their own (sb) */
    };
};

#if defined(__mips__)
SLY2_SIZE_CHECK(SO, 0x150);
SLY2_OFFSET_CHECK(SO, pxfLinear, 0x58);
SLY2_OFFSET_CHECK(SO, pxfAngular, 0x5C);
SLY2_OFFSET_CHECK(SO, pxfRoot, 0x60);
SLY2_OFFSET_CHECK(SO, dlChild, 0x64);
SLY2_OFFSET_CHECK(SO, ploChildEnd, 0x70);
SLY2_OFFSET_CHECK(SO, field_0x13C, 0x13C);
SLY2_OFFSET_CHECK(SO, cxf, 0x50);
SLY2_OFFSET_CHECK(SO, axf, 0x54);
SLY2_OFFSET_CHECK(SO, globset, 0x80);
SLY2_OFFSET_CHECK(SO, field_0xD0, 0xD0);
SLY2_OFFSET_CHECK(SO, field_0x134, 0x134);
SLY2_OFFSET_CHECK(SO, cgeom, 0xE0);
SLY2_OFFSET_CHECK(SO, ageom, 0xE4);
SLY2_OFFSET_CHECK(SO, pphys, 0xE8);
SLY2_OFFSET_CHECK(SO, poxa, 0xEC);
SLY2_OFFSET_CHECK(SO, uFade, 0x12C);
SLY2_OFFSET_CHECK(SO, duFade, 0x130);
SLY2_OFFSET_CHECK(SO, grfso, 0x148);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void AddSoGeomToOxa(SO *pso, GEOM *pgeom);
void RecalcSoLocked(SO *pso);
void RemoveSoGeomFromOxa(SO *pso, GEOM *pgeom);
void RemoveSoGeomsFromOxa(SO *pso);
void ReleaseSoRoHierarchy(SO *pso);
void CacheSoGeomWorlds(SO *pso);
void QueueSoOxaRecalc(SO *pso);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct PATHZONE;

extern "C" {
void AddAloToRenderTree(SO *pso);
void AddSoGeomsToOxa(SO *pso);
void DiscardSoXps(SO *pso);
void RemoveAloFromRenderTree(SO *pso);
void UpdateSoRo(SO *pso);
void SetSoPathzone(SO *so, PATHZONE *region);
void RefreshSoRenderOptions(SO *pso);
void UnqueueSoOxaRecalc(SO *pso);
void HideAloGlobs(SO *pso);
}
#endif

#endif
