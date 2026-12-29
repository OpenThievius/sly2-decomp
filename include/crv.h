/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CRV, a curve (the object InitCrv, CloneCrv, MeasureCrv work on): class 10 of retail's class table (0x190 bytes), an LO subclass
   (ConstructRopeSim calls its slot 31, LO's PmatWorld). Fields: crvk (the kind: FindCrvClosestPointFromU, LoadCrvFromBrx, SFromCrvU,
   UFromCrvS), closed (func_001CBA68, func_001CBAC0, UWrapCrv; pzo_hide.h's AttachCrv_FGetWrapRange and AttachCrv_GetParam read the same
   word), ccv (the control-point count: ConstructRopeSim, GoalAlertStand_Update, GoalPostWatch_SetState), au and as (the u and s of each control point:
   UMinCrv, UMaxCrv, UWrapCrv; SMinCrv, SMaxCrv), apos (the point array: the same three as ccv, plus GoalPatrol_InodeChooseTarget), field_0x148 and
   icvHint (InitCrv and InvalidateCrvCache both write them), pattach (PattachCrv makes it, CloneCrv drops it, ProjectCrvTransform
   updates it). InitCrv, UWrapCrv and the other readers named here are methods of the curve. C and C++. */
#ifndef SLY2_CRV_H
#define SLY2_CRV_H
#include "types.h"

/* the arc-length samples of a curve segment (CRV::mpisamps): at CRV_SAMPLE_SPANS equal steps of the segment, both ends included */
#define CRV_SAMPLE_SPANS 10
#define CRV_SAMPLE_COUNT (CRV_SAMPLE_SPANS + 1)

struct ROPESIM;
#ifdef __cplusplus
#include "lo.h"
struct CRV : LO {
    u8 unknown_0x50[0x10];
    /* 0x60 */ f32 mat[16];      /* PcrvNew (the constructor) sets it to the identity: the curve's own matrix (the name is a guess) */
    u8 unknown_0xA0[0x40];
#else
struct CRV {
    u8 unknown_0x0[0xE0];
#endif
    /* 0xE0 */ s32 crvk;         /* the kind: 0 for a line (CRVL), else a curve (CRVC) */
    /* 0xE4 */ s32 closed;       /* nonzero for a closed curve: UWrapCrv wraps a parameter into [au[0], au[ccv - 1]]; func_001CBA68 has
                                    no wrap range at 0; func_001CBAC0 clamps the arc length when open */
    /* 0xE8 */ s32 ccv;
    /* 0xEC */ f32 *au;          /* UMinCrv reads the first, UMaxCrv the last, UWrapCrv both */
    /* 0xF0 */ f32 *as;          /* SMinCrv reads the first, SMaxCrv the last */
    /* 0xF4 */ QW *apos;
    u8 unknown_0xF8[0x8];
    /* 0x100 */ QW arowCurve[4]; /* FillCrvcCache transforms curve points and tangents through these rows */
    /* 0x140 */ QW *field_0x140; /* LoadCrvFromBrx allocates and reads ccv vectors into it when crvk is not 0 */
    /* 0x144 */ QW *field_0x144; /* the same: the second array */
    /* 0x148 */ s32 field_0x148; /* InitCrv and InvalidateCrvCache set -1 */
    /* 0x14C */ f32 mpisamps[CRV_SAMPLE_COUNT]; /* the cache FillCrvcCache fills for a curve segment: SFromCrvU and UFromCrvS read the arc-length samples (11 of 0x2C bytes, agreed by the two readers) */
    /* 0x178 */ s32 icvHint;     /* the last segment found: IcvFindCrvS and IcvFindCrvU read and write it; InitCrv sets 1, InvalidateCrvCache 0 */
    /* 0x17C */ struct ROPESIM *pattach; /* the rope simulation PattachCrv makes; CloneCrv drops it, ProjectCrvTransform updates it */
};

#ifdef __cplusplus
struct CRVEX;
/* A curve with its excluded ranges: the class ends at 0x190, but the classes derived from CRV here still count from 0x180 */
struct CRVRANGES : CRV {
    /* 0x180 */ struct CRVEX *ranges; /* EnsureCrvExcludedRanges allocates it, BuildCrvExcludedRanges fills it; GoalFollowCurve_Advance, PpointChooseSpawn */
};
#endif

#if defined(__mips__)
typedef char check_CRV_crvk[((unsigned int)&((struct CRV *)0)->crvk == 0xE0) ? 1 : -1];
typedef char check_CRV_ccv[((unsigned int)&((struct CRV *)0)->ccv == 0xE8) ? 1 : -1];
typedef char check_CRV_pattach[((unsigned int)&((struct CRV *)0)->pattach == 0x17C) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int IcvFindCrvS(CRV *pcrv, float s, float *pds, float *pdsSeg);
int IcvFindCrvU(CRV *pcrv, float u, float *pdu, float *pduSeg);
float SRadiusCrv(CRV *pcrv);
float SRandNearCrv(CRV *pcrv, float s, float ds);
f32 UWrapCrv(CRV *crv, f32 u);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
float SLimitCrv(CRV *pcrv, float s);
}
#endif

#endif
