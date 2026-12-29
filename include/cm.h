/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CM, the camera manager, and CPP, the priority of its policy records. C++ only (include/cplcy.h has CPLCY, the policy classes
   and the C view of CM).

   CM: one static global at 0x2DDF40 (g_cm), built by CM_Construct (0x14D3D8) and torn down by CM_Destruct, which ends in
   BASIC_Destruct: a BASIC (lo.h) with its own vtable at 0x2CA4D0 (slots 1 to 6, slot 6 PclassinfoCm). Its methods are the
   functions of retail's file 0x14D470-0x14FAC8 (src/new_14d1d0/new_14d1d0_14d470.cpp). Its policy members, 0x3A0 to 0x618, are
   the objects CM_Construct initialises in turn (InitCpman, InitCptn, InitCplook, InitCplcyCamobj, func_00151208, func_00151610,
   InitK30Cam, func_001518C8, InitCplcy) and InitCm resets at the same offsets: each is one of cplcy.h's policy classes (CPLCY
   and the classes derived from it).

   The field rule is lo.h's: a field is here when a method of the class reads it (the class is certain), with its readers.
   Names: `source:sly1` is TheOnlyZac/sly1's CM (CC0, THIRD_PARTY_NOTICES.md); the others are ours, from the readers. */
#ifndef SLY2_CM_H
#define SLY2_CM_H
#include "types.h"
#include "sly2.h"
#include "lo.h"
#include "cplcy.h"
#include "rgba.h" /* CM::rgbaFog: SetCmRgbaFog and InitCm read it as one unaligned word */

struct SO;
struct BSPZONE; /* the zone bevy_camera_cm_14e148 records: bspzone.h */

/* The camera's definition of its focus, 0x50 bytes: SO slot 50 (GetSoCpdefi) fills the first 0x40, GetCmCpdefi adds posAdjust.
   source:sly1 CPDEFI (posBase, vBase there) */
struct CPDEFI {
    /* 0x0 */ s32 grfcpd;          /* GetSoCpdefi */
    u8 unknown_0x4[0xC];
    /* 0x10 */ QW pos;             /* GetSoCpdefi; GetCmCpdefi adds the adjustment to it */
    /* 0x20 */ QW vel;             /* GetSoCpdefi */
    /* 0x30 */ f32 radHome;        /* CalcCmAdjust */
    /* 0x34 */ f32 sAdjust;        /* CalcCmAdjust */
    /* 0x38 */ f32 tMoveLast;      /* GetSoCpdefi */
    /* 0x3C */ s32 cfk;            /* GetSoCpdefi */
    /* 0x40 */ QW posAdjust;       /* GetCmCpdefi, AdjustCmCpdefi: pos plus CM::dposAdjust */
};

/* The fog function the renderer reads, 0x10 bytes: BuildCmFgfn fills it. source:sly1 FGFN */
struct FGFN {
    /* 0x0 */ f32 duFogBias;           /* FitRecipFunction's first result, biased by 8417280 */
    /* 0x4 */ f32 ruFog;               /* FitRecipFunction's second result */
    /* 0x8 */ f32 sNearFog;            /* CM::sNearFog */
    /* 0xC */ f32 duFogPlusClipBias;   /* duFogBias + 8192 */
};

/* SMP with a limit on how fast the speed itself may change: a smoothing block for GSmoothA (the type its mangled name takes,
   ApproachValueClampingVelocity); only InitCm writes it, 0x10 bytes */
struct SMPA {
    /* 0x0 */ f32 cruiseSpeed;     /* InitCm: 0.5 */
    /* 0x4 */ f32 endSpeed;        /* InitCm: 0; UpdateTankFov scales it */
    /* 0x8 */ f32 rampTime;        /* InitCm: 0.1 */
    /* 0xC */ f32 maxAcceleration; /* InitCm: 10.0; ApproachValueClampingVelocity: the limit on how fast the speed itself changes, off at 0 */
};

/* A policy record's priority: SetCmPolicy and RevokeCmPolicy take one (3CPP in their mangled names), CPR keeps it. The values are
   those the callers pass; the names marked source:sly1 are TheOnlyZac/sly1's CPP (CC0; Sly 1's values, a hypothesis here), the
   others are ours from the callers. */
enum CPP {
    CPP_NONE = -1,           /* SetTnTns (TNS_OFF), Warp_Start: revoke whatever the record holds. source:sly1 CPP_Nil */
    CPP_BASE = 0,            /* InitCm: the base policy, cpman. source:sly1 CPP_Base */
    CPP_DEFAULT = 1,         /* OnPoActive: the tunnel policy for a PO without a tunnel. source:sly1 CPP_Default */
    CPP_TUNNEL_PRI0 = 2,     /* SetTnTns passes CPP_TUNNEL_PRI0 + the tunnel's priority. source:sly1 CPP_Tunnel_Pri0 */
    CPP_TUNNEL_PRI1 = 3,     /* source:sly1 CPP_Tunnel_Pri1 */
    CPP_TUNNEL_PRI2 = 4,     /* source:sly1 CPP_Tunnel_Pri2 */
    CPP_TUNNEL_PRI3 = 5,     /* source:sly1 CPP_Tunnel_Pri3 */
    CPP_LOOK_AROUND = 6,     /* SetGuardLookAroundPolicy: cplookat. source:sly1 CPP_LookAround */
    CPP_ANIMATED = 7,        /* no Sly 2 caller. source:sly1 CPP_Animated */
    CPP_MANUAL_OVERRIDE = 8, /* no Sly 2 caller. source:sly1 CPP_ManualOverride */
    CPP_TANK = 9,            /* OnTankActive: cpattach (Sly 1's 9 is CPP_UserTestWalkthrough) */
    CPP_CAMOBJ = 10          /* Camobj_PostLoLoad, Camobj_AddLoHierarchy: cplcyCamobj (Sly 1's CPP_Max) */
};

/* One policy record, 0x10 bytes: RevokeCmPolicy compares and copies them. source:sly1 CPR (psoFocus) */
struct CPR {
    /* 0x0 */ CPP cpp;             /* RevokeCmPolicy, UpdateCmLast */
    /* 0x4 */ CPLCY *pcplcy;       /* RevokeCmPolicy, UpdateCmLast, bevy_camera_cm_14d650, SetCmRadFovTarget, bevy_camera_cm_14f630 */
    /* 0x8 */ SO *psoFocus;        /* RevokeCmPolicy, UpdateCmLast */
    /* 0xC */ void *pv;            /* RevokeCmPolicy */
};

struct CM : BASIC {
    /* 0x10 */ struct BSPZONE *pregion; /* bevy_camera_cm_14e148 records the region UpdateCmBspzone ranks first; InitCm clears it */
    /* 0x14 */ s32 field_0x14;     /* bevy_camera_cm_14e148: the region's word 0xE0; InitCm: 0xFF */
    /* 0x18 */ f32 rMrdRatio;      /* SetCmMrdRatio; RecalcCmFrustrum divides it by radFov; InitCm: 1.0 */
    /* 0x1C */ f32 rMrd;           /* RecalcCmFrustrum: at least 1; InitCm: 1.0. source:sly1 rMRD */
    /* 0x20 */ f32 radFov;         /* RecalcCmFrustrum, SetCmFov, UpdateCmLast. source:sly1 radFOV */
    /* 0x24 */ f32 radFovTarget;   /* SetCmFov, UpdateCmLast, SetCmRadFovTarget; ActivateCpattach, DeactivateCplcy (was field_0x24) */
    /* 0x28 */ f32 dradFov;        /* SetCmFov clears it; UpdateCmLast smooths radFov with it */
    /* 0x2C */ SMPA smpaFov;       /* UpdateCmLast passes it to GSmoothA; InitCm */
    /* 0x3C */ f32 rAspect;        /* RecalcCmFrustrum; InitCm: 1.2987015. source:sly1 */
    /* 0x40 */ f32 xScreenRange;   /* RecalcCmFrustrum. source:sly1 */
    /* 0x44 */ f32 yScreenRange;   /* RecalcCmFrustrum. source:sly1 */
    /* 0x48 */ f32 sRadiusNearClip; /* RecalcCmFrustrum. source:sly1 */
    /* 0x4C */ f32 sNearClip;      /* SetCmNearClip, RecalcCmFrustrum; ActivateCplcy saves it. source:sly1 */
    /* 0x50 */ f32 sFarClip;       /* SetCmFarClip, RecalcCmFrustrum. source:sly1 */
    u8 unknown_0x54[0xC];
    /* 0x60 */ MATRIX4 mat;        /* row 3 the position: SetCmPosMat, SetCmMat, SetCmPos, SetCmEulerDegrees, UpdateCmBspzone; InitCm */
    /* 0xA0 */ VECTOR anormalFrustrumTranspose[3]; /* anormalFrustrum transposed, one row per axis, lane i plane i: UpdateCmMat4
                                      writes it; FInsideCmFrustrum, RenderGlobset and RenderGlobsetTree load the rows into VU0 with
                                      mat's position. source:sly1 */
    /* 0xD0 */ VECTOR anormalFrustrumWideTranspose[3]; /* anormalFrustrumWide, transposed: UpdateCmMat4 */
    /* 0x100 */ MATRIX4 matProj;   /* RecalcCmFrustrum (BuildSimpleProjectionMatrix). source:sly1 */
    /* 0x140 */ MATRIX4 matClip;   /* DrawPassSetupCamera and dmas_dzg_157fa0 send it as the first matrix; FlushRenderRecords uploads it to VU1
                                      with mat when there is no stereo pass (guess: name) */
    /* 0x180 */ MATRIX4 matClipToWorld; /* UpdateCmMat4: matClip inverted (FInvertMatrix4). source:sly1 */
    /* 0x1C0 */ VECTOR anormalFrustrum[4]; /* UpdateCmMat4: BuildFrustrum's four plane normals from xScreenRange, yScreenRange
                                      and mat. source:sly1 */
    /* 0x200 */ VECTOR anormalFrustrumWide[4]; /* UpdateCmMat4: BuildFrustrum again with the screen ranges scaled by 7.93 and
                                      18.1 */
    /* 0x240 */ f32 sNearFog;      /* SetCmNearFog, BuildCmFgfn; InitCm. source:sly1 */
    /* 0x244 */ f32 sFarFog;       /* SetCmFarFog, BuildCmFgfn; InitCm. source:sly1 */
    /* 0x248 */ f32 uFogMax;       /* SetCmUFogMax, BuildCmFgfn; InitCm. source:sly1 */
    /* 0x24C */ RGBA rgbaFog;      /* SetCmRgbaFog, InitCm. source:sly1 */
    /* 0x250 */ FGFN fgfn;         /* RecalcCmFrustrum (BuildCmFgfn). source:sly1 */
    /* 0x260 */ SO *psoCpdefi;     /* UpdateCmLast, GetCmCpdefi: the object cpdefi was read from */
    u8 unknown_0x264[0xC];
    /* 0x270 */ CPDEFI cpdefi;     /* UpdateCmLast, GetCmCpdefi */
    /* 0x2C0 */ QW dposAdjust;     /* ResetCmAdjust, AdjustCmCpdefi (sprung with vAdjust) */
    /* 0x2D0 */ VECTOR vAdjust;    /* ResetCmAdjust clears x, y, z; AdjustCmCpdefi */
    /* 0x2E0 */ QW field_0x2E0;    /* AdjustCmCpdefi springs it to zero (g_2a2dd0) or holds it */
    /* 0x2F0 */ VECTOR field_0x2F0; /* ResetCmAdjust clears x, y, z; AdjustCmCpdefi */
    /* 0x300 */ s32 fCut;          /* UpdateCmLast, SetResetFlag (at least 1), bevy_camera_cm_14d8d8 (at least 2). source:sly1 */
    /* 0x304 */ f32 field_0x304;   /* bevy_camera_cm_14d8d8 */
    /* 0x308 */ f32 field_0x308;   /* bevy_camera_cm_14d8d8 */
    /* 0x30C */ s32 ccpr;          /* RevokeCmPolicy, UpdateCmLast, bevy_camera_cm_14d650; InitCm. source:sly1 */
    /* 0x310 */ CPR acpr[8];       /* RevokeCmPolicy, UpdateCmLast (the first is the current policy). source:sly1 */
    /* 0x390 */ f32 tActivateCplcy; /* RevokeCmPolicy: the clock's time when it activates the new first policy. source:sly1 */
    u8 unknown_0x394[0xC];
    /* 0x3A0 */ CPLCY cpman;       /* InitCpman; InitCm sets it as the base policy (SetCmPolicy, CPP 0). source:sly1 */
    /* 0x3B0 */ CPTN cptn;         /* the tunnel policy: InitCptn; SetTnTns, OnPoActive set it */
    /* 0x450 */ CPLOOK cplook;     /* the look policy: InitCplook; Warp_Start revokes it; CM_Destruct releases its ambience and
                                      field_0x38. source:sly1 */
    /* 0x4A8 */ CPLCYCAMOBJ cplcyCamobj; /* InitCplcyCamobj; Camobj_PostLoLoad sets it (CPP_CAMOBJ) */
    /* 0x4C0 */ CPCLOSE cpclose;   /* func_00151208 */
    /* 0x500 */ CPPOLICY cppolicy; /* func_00151610 */
    /* 0x520 */ K30CAM k30cam;     /* InitK30Cam; Warp_Start revokes it; CM_Destruct releases field_0xC0 and field_0xC4 */
    /* 0x5F0 */ CPATTACH cpattach;    /* no fields of its own, 0x10 bytes: func_001518C8 (vtable g_vtableCpattach, ActivateCpattach);
                                      OnTankActive sets it (CPP_TANK) */
    /* 0x600 */ CPLOOKAT cplookat; /* CM_Construct; SetGuardLookAroundPolicy sets it (CPP_LOOK_AROUND) */
    /* 0x618 */ f32 tJolt;         /* JoltCm: the clock's time; InitCm: -10.0. source:sly1 */
    /* 0x61C */ s32 nJolt;         /* JoltCm; InitCm: -1 */
    /* 0x620 */ f32 sStereo;       /* UpdateCmLast smooths it to sStereoTarget; bevy_camera_cm_14d650 clears it */
    /* 0x624 */ f32 sStereoTarget; /* UpdateCmLast; bevy_camera_cm_14d650: 10.0 */
};

extern "C" CM g_cm; /* the camera manager */

#if defined(__mips__)
typedef char check_CPDEFI_size[(sizeof(CPDEFI) == 0x50) ? 1 : -1];
typedef char check_CPR_size[(sizeof(CPR) == 0x10) ? 1 : -1];
typedef char check_CM_radFovTarget[((unsigned int)&((CM *)0)->radFovTarget == 0x24) ? 1 : -1];
typedef char check_CM_anormalFrustrumTranspose[((unsigned int)&((CM *)0)->anormalFrustrumTranspose == 0xA0) ? 1 : -1];
typedef char check_CM_matProj[((unsigned int)&((CM *)0)->matProj == 0x100) ? 1 : -1];
typedef char check_CM_anormalFrustrum[((unsigned int)&((CM *)0)->anormalFrustrum == 0x1C0) ? 1 : -1];
typedef char check_CM_sNearFog[((unsigned int)&((CM *)0)->sNearFog == 0x240) ? 1 : -1];
typedef char check_CM_cpdefi[((unsigned int)&((CM *)0)->cpdefi == 0x270) ? 1 : -1];
typedef char check_CM_acpr[((unsigned int)&((CM *)0)->acpr == 0x310) ? 1 : -1];
typedef char check_CM_cptn[((unsigned int)&((CM *)0)->cptn == 0x3B0) ? 1 : -1];
typedef char check_CM_cplcyCamobj[((unsigned int)&((CM *)0)->cplcyCamobj == 0x4A8) ? 1 : -1];
typedef char check_CM_cpclose[((unsigned int)&((CM *)0)->cpclose == 0x4C0) ? 1 : -1];
typedef char check_CM_cppolicy[((unsigned int)&((CM *)0)->cppolicy == 0x500) ? 1 : -1];
typedef char check_CM_cpattach[((unsigned int)&((CM *)0)->cpattach == 0x5F0) ? 1 : -1];
typedef char check_CM_cplook[((unsigned int)&((CM *)0)->cplook == 0x450) ? 1 : -1];
typedef char check_CM_k30cam[((unsigned int)&((CM *)0)->k30cam == 0x520) ? 1 : -1];
typedef char check_CM_cplookat[((unsigned int)&((CM *)0)->cplookat == 0x600) ? 1 : -1];
typedef char check_CM_tJolt[((unsigned int)&((CM *)0)->tJolt == 0x618) ? 1 : -1];
typedef char check_CM_sStereoTarget[((unsigned int)&((CM *)0)->sStereoTarget == 0x624) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
QW ConvertCmWorldToScreen(CM *camera, QW position);
int FInsideCmMrd(CM *pcm, QW offset, float *pt, float radius);
void UpdateCmLast(CM *pcm);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct MATRIX4;

extern "C" {
void SetCmPosMat(CM *pcm, MATRIX4 *pmat);
}
#endif

#endif
