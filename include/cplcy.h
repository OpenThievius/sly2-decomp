/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CPLCY, the base of the camera manager's policies, and the policy classes (C and C++).

   CPLCY: 0x10 bytes, three words and the vtable pointer at 0xC (after the first virtual class's own fields, as lo.h explains).
   Every policy vtable (g_vtableCplcy for the base, InitCplcy) has seven slots after the type-info entry, declared here in slot
   order; a signature is written only where a caller shows it (RevokeCmPolicy, UpdateCmLast, bevy_camera_cm_14d650), the others
   are `void ()` placeholders.

   The policy classes are named from the functions that use them: CPTN (InitCptn, the tunnel), CPLOOK (InitCplook), CPLCYCAMOBJ
   (InitCplcyCamobj), CPCLOSE (bevy_camera_looks_activate's "Close"), CPPOLICY (bevy_camera_policy_*: a policy that holds a
   CPHOLDER, whose object it calls through a vtable entry), K30CAM (bevy_classes_k30_cam_*), CPLOOKAT (ActivateCplookat). Each one's
   size is the distance between its member and the next in the camera manager (cm.h's CM, which CM_Construct and InitCm build at
   those offsets). The field rule is lo.h's: a field read by one of the class's own functions (its init function or a function
   of its vtable) is enough.

   In C++ each policy class derives from CPLCY (its own fields start at 0x10, after the base's vtable pointer) and cm.h's CM holds
   them as members. In C, CPLCY is a plain struct whose vtable pointer is a field, and each policy class starts with the base's
   words as CPLCY_C_HEADER: the C sources set `vtable` themselves after InitCplcy (CPLCY_BASE and CPLCY_C_HEADER give the one
   field list both languages). The C view of CM at the end has only what the C sources read. */
#ifndef SLY2_CPLCY_H
#define SLY2_CPLCY_H
#include "types.h"

#ifdef __cplusplus
#include "lo.h" /* SLY2_HOST_TRAP: off MIPS a virtual needs a body so a host class can be constructed (an unoverridden slot traps) */
#ifdef __mips__
/* the MIPS build declares the slots as before: retail's tables are stored by hand (cmhost.h has the host's overrides) */
#define CPHOST_CPLCY_DESTRUCT ;
#define CPHOST_CPLCY_ACTIVATE ;
#define CPHOST_CPLCY_DEACTIVATE ;
#define CPHOST_CPLCY_SET ;
#define CPHOST_CPLCY_REVOKE ;
#define CPHOST_CPLCY_UPDATE ;
#define CPHOST_CPLCY_RESET ;
#define CPHOST_SLOTS_CPATTACH
#define CPHOST_SLOTS_CPPOLICY
#define CPHOST_SLOTS_CPCLOSE
#define CPHOST_SLOTS_K30CAM
#define CPHOST_SLOTS_CPLOOK
#define CPHOST_SLOTS_CPLOOKAT
#define CPHOST_SLOTS_CPTN
#define CPHOST_SLOTS_CPLCYCAMOBJ
#else
#include "cmhost.h"
#endif
struct SO;
struct JOY;
struct CPDEFI;

struct CPLCY {
    /* 0x0 */ s32 active;              /* DeactivateCplcy clears it (ActivateCplcy stores its argument) */
    /* 0x4 */ f32 savedRadFovTarget;   /* ActivateCplcy saves CM::radFovTarget, DeactivateCplcy puts it back; SetCmRadFovTarget sets it
                                          on the current policy */
    /* 0x8 */ f32 savedNearClip;       /* ActivateCplcy saves CM::sNearClip, DeactivateCplcy hands it to SetCmNearClip;
                                          bevy_camera_cm_14f630 sets it on the current policy */
    /* 0xC: the vtable pointer */
    virtual void Destruct() CPHOST_CPLCY_DESTRUCT                      /* 1: CPLCY_Destruct */
    virtual void Activate(SO *pso, void *pv) CPHOST_CPLCY_ACTIVATE     /* 2: ActivateCplcy; RevokeCmPolicy passes the new first record's object and data */
    virtual void Deactivate(SO *pso, void *pv) CPHOST_CPLCY_DEACTIVATE   /* 3: DeactivateCplcy; RevokeCmPolicy passes the old first record's */
    virtual void Set(void *pv) CPHOST_CPLCY_SET                   /* 4: SetCplcy; SetCmPolicy passes the new record's data */
    virtual void Revoke(void *pv) CPHOST_CPLCY_REVOKE                /* 5: RevokeCplcy; RevokeCmPolicy passes each revoked record's data */
    virtual void Update(CPDEFI *pcpdefi, JOY *pjoy) CPHOST_CPLCY_UPDATE /* 6: UpdateCplcy; UpdateCmLast passes the focus's CPDEFI (or 0) and a
                                                     controller: g_joy or g_joyIdle by g_2dfbc0 (both JOYs, joy.h) */
    virtual void Reset() CPHOST_CPLCY_RESET                         /* 7: ResetCplcy; bevy_camera_cm_14d650 calls it on every record */
};
#define CPLCY_BASE : CPLCY
#define CPLCY_C_HEADER
#ifdef __mips__
/* The base's words with the vtable pointer as a field: the MIPS build of the policies' init functions stores retail's table by hand, as the C
   sources did (a C++ CPLCY has no such field). Off MIPS they build the real class. */
struct CPLCYVIEW {
    s32 active;
    f32 savedRadFovTarget;
    f32 savedNearClip;
    void *vtable;
};

/* BASIC's three words and the vtable pointer at 0xC, for CM_Construct's by-hand store */
struct BASICVIEW {
    void *pframe;
    void *psidebag;
    void *psubFirst;
    void *vtable;
};
#endif
#else
/* C view of CPLCY: the vtable pointer is a plain field */
struct CPLCY {
    /* 0x0 */ s32 active; /* DeactivateCplcy clears it (ActivateCplcy stores its argument) */
    /* 0x4 */ f32 savedRadFovTarget; /* DeactivateCplcy copies it back to CM::radFovTarget (ActivateCplcy saves it) */
    /* 0x8 */ f32 savedNearClip; /* DeactivateCplcy hands it to SetCmNearClip (ActivateCplcy saves the camera manager's) */
    /* 0xC */ void *vtable; /* InitCplcy sets it; func_00151208, func_00151610, func_001518C8, InitCpman, CM_Construct set their own */
};
#define CPLCY_BASE
#define CPHOST_SLOTS_CPATTACH
#define CPHOST_SLOTS_CPPOLICY
#define CPHOST_SLOTS_CPCLOSE
#define CPHOST_SLOTS_K30CAM
#define CPHOST_SLOTS_CPLOOK
#define CPHOST_SLOTS_CPLOOKAT
#define CPHOST_SLOTS_CPTN
#define CPHOST_SLOTS_CPLCYCAMOBJ
#define CPLCY_C_HEADER u8 unknown_0x0[0xC]; /* CPLCY's words */ void *vtable; /* 0xC: CPLCY's vtable pointer */
#endif

/* CPTN, the tunnel's camera policy, 0xA0 bytes: InitCptn (the vtable), DeactivateFollowCameraController and ResetFollowCameraController (the destructor)
   read the tunnel and its steering function at 0x10 and 0x14 */
struct CPTN CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPTN
    /* 0x10 */ struct TN *ptn;
    /* 0x14 */ struct TNFN *ptnfn;
    /* 0x18 */ f32 pan;        /* UpdateCptn, to 0x6C: the camera about the focus, as spherical coordinates */
    /* 0x1C */ f32 tilt;
    /* 0x20 */ f32 rad;
    /* 0x24 */ f32 dradSpring; /* the look's offset, sprung to TNFN::panLook; ActivateFollowCameraController starts it there */
    /* 0x28 */ s32 fManual;    /* the camera turns to panManual and tiltManual */
    /* 0x2C */ f32 panManual;
    /* 0x30 */ f32 tiltManual;
    /* 0x34 */ s32 ftnd;       /* the view of the tunnel it takes: 1 forward, 2 reverse, 4 free, 0 for none yet */
    /* 0x38 */ s32 fReset;     /* ActivateFollowCameraController sets it, UpdateCptn clears it at its end */
    /* 0x3C */ s32 fLocked;
    /* 0x40 */ f32 dpan;       /* the turning speeds */
    /* 0x44 */ f32 dtilt;
    /* 0x48 */ f32 tManual;    /* the last time the player turned the camera */
    /* 0x4C */ f32 panCylinder;
    /* 0x50 */ f32 panFwd;     /* the tunnel's two views at the last update */
    /* 0x54 */ f32 tiltFwd;
    /* 0x58 */ f32 panRev;
    /* 0x5C */ f32 tiltRev;
    /* 0x60 */ f32 tCut;
    /* 0x64 */ f32 gSmooth;
    /* 0x68 */ f32 vrad;       /* the spring speeds of rad and dradSpring */
    /* 0x6C */ f32 vtilt;
    /* 0x70 */ QW posEye;      /* UpdateCptn, ActivateFollowCameraController */
    /* 0x80 */ f32 tClear;     /* CheckFollowCameraTargetInSight: the last time the focus was in sight */
    /* 0x84 */ f32 dpanLook;   /* UpdateCptn: what is left of the look's turn after a change of policy, and its speeds */
    /* 0x88 */ f32 dtiltLook;
    /* 0x8C */ f32 vpanLook;
    /* 0x90 */ f32 vtiltLook;
    u8 unknown_0x94[0xC];
};

/* CPLOOK, the look policy, 0x58 bytes */
struct CPLOOK CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPLOOK
    /* 0x10 */ f32 radPan;     /* the pan the look camera aims at: ActivateCplook decomposes the camera's matrix into it, UpdateCplook integrates it, DeactivateCplook turns the camera back by it */
    /* 0x14 */ f32 radTilt;    /* the same for the tilt */
    /* 0x18 */ f32 dradPan;    /* the pan speed: UpdateCplook smooths it, ActivateCplook clears it */
    /* 0x1C */ f32 dradTilt;   /* the tilt speed */
    /* 0x20 */ f32 u;  /* the zoom, 0 to 1: the right stick moves it, and the fov goes from fovMax (0) to fovMin (1) */
    /* 0x24 */ f32 du; /* the speed of u; it drives the ambience */
    /* 0x28 */ f32 field_0x28; /* InitCplook: 7.0; ActivateCplook divides the camera's fov by it (the zoom factor) */
    /* 0x2C */ f32 fovMin;     /* UpdateCplook mixes fovMax with it by u; ActivateCplook sets it to the camera's fov / field_0x28 */
    /* 0x30 */ f32 fovMax;     /* ActivateCplook sets it to the camera's fov */
    /* 0x34 */ void *ambience; /* reference pointer (UpdateCplook's pamb); InitCplook and bevy_camera_looks_reset clear it;
                                  CM_Destruct releases it */
    /* 0x38 */ void *field_0x38; /* reference pointer, cleared and released the same way */
    /* 0x3C */ f32 radPanMin;  /* the pan limits: ActivateCplook sets the four limits from fixed ranges (the focus a JT) or around the focus's heading */
    /* 0x40 */ f32 radPanMax;
    /* 0x44 */ f32 radTiltMin; /* the tilt limits, clamped by GLimitLm */
    /* 0x48 */ f32 radTiltMax;
    /* 0x4C */ f32 radPanSaved;  /* ActivateCplook saves the camera's pan, DeactivateCplook turns the camera back to it (not for a JT) */
    /* 0x50 */ f32 radTiltSaved;
    /* 0x54 */ s32 cActivate;  /* ActivateCplook increments it */
};

/* CPLCYCAMOBJ, the policy of a camera object, 0x18 bytes: InitCplcyCamobj (vtable g_vtableCplcyCamobj) */
struct CPLCYCAMOBJ CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPLCYCAMOBJ
    /* 0x10 */ struct LO *pcamobj; /* CplcyCamobj_Update: the camera object it follows (PosLoWorld, PmatLoWorld) */
    u8 unknown_0x14[0x4];
};

/* CPCLOSE, 0x40 bytes: func_00151208 (vtable D_002CD450, bevy_camera_looks_*) */
struct CPCLOSE CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPCLOSE
    /* 0x10 */ s32 xf;    /* bevy_camera_looks_activate (the class's own activate, slot 2) stores its third argument, the transform it aims */
    /* 0x14 */ s32 lookat; /* ReleaseAct frees it; bevy_camera_looks_activate stores it */
    /* 0x18 */ f32 tJiggle; /* bevy_camera_looks_activate sets it to -1; bevy_camera_looks_update: when the next posJiggle is drawn */
    u8 unknown_0x1C[0x4];
    /* 0x20 */ QW posJiggle; /* bevy_camera_looks_update: the random target the look-at springs toward (x is 0) */
    /* 0x30 */ QW velLook;   /* bevy_camera_looks_update: the velocity of the look-at's target */
};

struct CPVTABLE {
    u8 unknown_0x0[8];
    /* 0x8 */ s16 delta_0x8;
    s16 unknown_0xA;
    /* 0xC */ void (*fn_0xC)(char *);
    /* 0x10 */ s16 delta_0x10;
    s16 unknown_0x12;
    /* 0x14 */ void (*fn_0x14)(char *);
};

struct CPOBJECT {
    u8 unknown_0x0[0xC];
#ifdef __cplusplus
    /* 0xC: the vtable pointer */
    virtual void Activate() SLY2_HOST_TRAP   /* bevy_camera_policy_activate */
    virtual void Deactivate() SLY2_HOST_TRAP /* bevy_camera_policy_deactivate */
#else
    /* 0xC */ struct CPVTABLE *vtable;
#endif
};

struct CPSTATE; /* one end of the blend; each reader defines the part it reads */

struct CPHOLDER {
    /* 0x0 */ struct CPSTATE *pfrom; /* bevy_camera_policy_update (0x151700): the two ends of the blend, */
    /* 0x4 */ struct CPSTATE *pto;
    /* 0x8 */ f32 duration;          /* its length in seconds */
    u8 unknown_0xC[0x4];
    /* 0x10 */ s32 icurve;           /* and its easing curve, a row of D_002BDA70 */
    /* 0x14 */ struct CPOBJECT *object;
};

struct CPSOURCE {
    u8 unknown_0x0[0xC];
    /* 0xC */ s32 field_0xC; /* bevy_camera_policy_deactivate tests it */
};

/* CPPOLICY, 0x20 bytes: func_00151610 (vtable D_002CD408, bevy_camera_policy_*) */
struct CPPOLICY CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPPOLICY
    /* 0x10 */ struct CPHOLDER *holder;
    u8 unknown_0x14[0xC];
};

/* K30CAM, 0xD0 bytes: InitK30Cam (vtable D_002CD498), bevy_classes_k30_cam_* */
struct K30CAM CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_K30CAM
    /* 0x10 */ s32 field_0x10; /* bevy_classes_k30_cam_150780 reads it as the target object */
    /* 0x14 */ s32 field_0x14;
    /* 0x18 */ f32 minDistance; /* bevy_classes_k30_cam_150ef0's minDistance */
    u8 unknown_0x1C[4];
    /* 0x20 */ QW position;      /* bevy_classes_k30_cam_150ef0 stores bevy_classes_k30_cam_150780's result; FK30CamAtPosition compares it with that result */
    /* 0x30 */ QW target;        /* bevy_classes_k30_cam_150ef0 stores bevy_classes_k30_cam_1507f8's result; FK30CamAtTarget compares it */
    /* 0x40 */ s32 active; /* its own flag (bevy_classes_k30_cam_set, func_00150E60, SetK30CamCurrent), not CPLCY::active; bevy_classes_k30_cam_update tests it */
    u8 unknown_0x44[0xC];
    /* 0x50 */ QW previousPosition; /* bevy_classes_k30_cam_150ef0 copies currentPosition to it; bevy_classes_k30_cam_update smooths it */
    /* 0x60 */ QW previousTarget;   /* the same, with currentTarget */
    /* 0x70 */ f32 previousDistance; /* the same, with currentDistance (update smooths it as the fov) */
    u8 unknown_0x74[0xC];
    /* 0x80 */ s128 currentPosition; /* bevy_classes_k30_cam_150ef0 */
    /* 0x90 */ s128 currentTarget;   /* bevy_classes_k30_cam_update loads it and previousTarget as Euler angles */
    /* 0xA0 */ f32 currentDistance;
    /* 0xA4 */ f32 radPan;       /* bevy_classes_k30_cam_activate_2 and bevy_classes_k30_cam_update decompose the camera's matrix into the pair */
    /* 0xA8 */ f32 radTilt;
    /* 0xAC */ f32 distance;     /* bevy_classes_k30_cam_150ef0 sets it to minDistance; FK30CamAtDistance compares it; update smooths it toward minDistance and clamps it to 0..1 */
    /* 0xB0 */ f32 rate;         /* bevy_classes_k30_cam_update: the speed of distance, it drives the ambience; activate_2 clears it */
    /* 0xB4 */ f32 field_0xB4; /* InitK30Cam: 7.0 */
    /* 0xB8 */ f32 fovMin;       /* bevy_classes_k30_cam_activate_2 sets it to the camera's fov / field_0xB4; update mixes it with fovMax */
    /* 0xBC */ f32 fovMax;       /* the same with the camera's fov */
    /* 0xC0 */ void *field_0xC0; /* reference pointers, cleared by bevy_classes_k30_cam_reset, released by CM_Destruct */
    /* 0xC4 */ void *field_0xC4;
    u8 unknown_0xC8[0x8];
};

/* CPLOOKAT, 0x18 bytes: InitCplcy, then vtable g_vtableCplookat (CM_Construct); ActivateCplookat stores its two arguments */
struct CPLOOKAT CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPLOOKAT
    /* 0x10 */ s32 field_0x10; /* ActivateCplookat's second argument */
    /* 0x14 */ s32 field_0x14; /* ActivateCplookat's first */
};

/* CPATTACH, the tank-attach policy (cm.h's cpattach, 0x10 bytes, no fields of its own): vtable g_vtableCpattach, ActivateCpattach */
struct CPATTACH CPLCY_BASE {
    CPLCY_C_HEADER
    CPHOST_SLOTS_CPATTACH
};

struct CPATTACHSOURCE {
    u8 unknown_0x0[0x1BC];
    /* 0x1BC */ f32 radFov; /* ActivateCpattach makes it the camera's target fov */
};

#ifndef __cplusplus
/* C view of cm.h's CM: the BASIC words CM_Construct clears and its vtable pointer, radFovTarget, and the policy members CM_Construct
   initialises (the same offsets as cm.h; each as its CPLCY header, which CM_Construct's init functions take) */
struct CM {
    /* 0x0 */ void *pframe;        /* BASIC::pframe */
    /* 0x4 */ void *psidebag;      /* BASIC::psidebag */
    u8 unknown_0x8[0x4];
    /* 0xC */ void *vtable;        /* CM_Construct: D_002CA4D0 */
    u8 unknown_0x10[0x14];
    /* 0x24 */ f32 radFovTarget;   /* CM::radFovTarget */
    u8 unknown_0x28[0x378];
    /* 0x3A0 */ struct CPLCY cpman;
    /* 0x3B0 */ struct CPLCY cptn;
    u8 unknown_0x3C0[0x90];
    /* 0x450 */ struct CPLCY cplook;
    u8 unknown_0x460[0x48];
    /* 0x4A8 */ struct CPLCY cplcyCamobj;
    u8 unknown_0x4B8[0x8];
    /* 0x4C0 */ struct CPLCY cpclose;
    u8 unknown_0x4D0[0x30];
    /* 0x500 */ struct CPLCY cppolicy;
    u8 unknown_0x510[0x10];
    /* 0x520 */ struct CPLCY k30cam;
    u8 unknown_0x530[0xC0];
    /* 0x5F0 */ struct CPLCY cpattach;
    /* 0x600 */ struct CPLCY cplookat;
};
#endif

#if defined(__mips__)
typedef char check_CPLCY_size[(sizeof(struct CPLCY) == 0x10) ? 1 : -1];
typedef char check_CPTN_size[(sizeof(struct CPTN) == 0xA0) ? 1 : -1];
typedef char check_CPLOOK_size[(sizeof(struct CPLOOK) == 0x58) ? 1 : -1];
typedef char check_CPLCYCAMOBJ_size[(sizeof(struct CPLCYCAMOBJ) == 0x18) ? 1 : -1];
typedef char check_CPCLOSE_size[(sizeof(struct CPCLOSE) == 0x40) ? 1 : -1];
typedef char check_CPPOLICY_size[(sizeof(struct CPPOLICY) == 0x20) ? 1 : -1];
typedef char check_K30CAM_size[(sizeof(struct K30CAM) == 0xD0) ? 1 : -1];
typedef char check_CPLOOKAT_size[(sizeof(struct CPLOOKAT) == 0x18) ? 1 : -1];
typedef char check_CPTN_ptn[((unsigned int)&((struct CPTN *)0)->ptn == 0x10) ? 1 : -1];
typedef char check_CPLOOK_ambience[((unsigned int)&((struct CPLOOK *)0)->ambience == 0x34) ? 1 : -1];
typedef char check_CPCLOSE_lookat[((unsigned int)&((struct CPCLOSE *)0)->lookat == 0x14) ? 1 : -1];
typedef char check_K30CAM_currentPosition[((unsigned int)&((struct K30CAM *)0)->currentPosition == 0x80) ? 1 : -1];
typedef char check_K30CAM_field_0xC4[((unsigned int)&((struct K30CAM *)0)->field_0xC4 == 0xC4) ? 1 : -1];
#endif

#ifdef __cplusplus
/* a C++ source that includes this header gets the camera manager too (cm.h includes this header first, so either order works) */
#include "cm.h"
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
QW PosCplookAnchor(CPLOOK *pcplook);
void UpdateCameraZoneRailPosition(CPTN *pcptn, CPDEFI *pcpdefi);
QW bevy_classes_k30_cam_150780(K30CAM *pcpz); /* where the camera stands */
QW bevy_classes_k30_cam_1507f8(K30CAM *pcpz); /* where it looks */
}
#endif

#endif
