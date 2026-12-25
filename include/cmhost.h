/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The camera manager's policy slots, for a host (off __mips__): each policy class overrides the virtuals its retail vtable fills with its own functions
   (D_002CD528 the base CPLCY and cpman, D_002CD3C0 CPATTACH, D_002CD408 CPPOLICY, D_002CD450 CPCLOSE, D_002CD498 K30CAM, D_002CD4E0 CPLOOK, D_002CD378 CPLOOKAT,
   D_002DB858 CPTN, D_002CAB90 CPLCYCAMOBJ); a slot a class leaves to the table it shares (Set, Revoke, Reset) is inherited. Each body calls the retail
   function with the object as its first argument and the virtual's own arguments after it; retail's functions keep their names and are reached through
   an alias bound by an asm label, so a source that declares the same name with another signature still compiles. C++ only; included by cplcy.h.

   Not wired, because retail's function takes something the virtual does not pass: CPTN::Update (UpdateCptn also reads a time step in $f12), which keeps
   the trapping default. Several of these functions are still assembly or unmatched (UpdateCpattach, the looks and policy updates, ActivateCplook...): a
   host links them only once the port supplies them, as for the menus (menuhost.h). */
#ifndef SLY2_CMHOST_H
#define SLY2_CMHOST_H
#ifdef __mips__
#error "cmhost.h is for a host build: a MIPS build stores retail's vtable by hand"
#endif

#define CPHOST_ALIAS(retail) extern "C" void host_##retail(void *, void *, void *) __asm__(#retail)
CPHOST_ALIAS(CPLCY_Destruct);
CPHOST_ALIAS(CPLCY_Destruct_thunk);
CPHOST_ALIAS(ActivateCplcy);
CPHOST_ALIAS(DeactivateCplcy);
CPHOST_ALIAS(SetCplcy);
CPHOST_ALIAS(RevokeCplcy);
CPHOST_ALIAS(UpdateCplcy_thunk);
CPHOST_ALIAS(ResetCplcy);
CPHOST_ALIAS(ActivateCpattach);
CPHOST_ALIAS(UpdateCpattach);
CPHOST_ALIAS(bevy_camera_policy_activate);
CPHOST_ALIAS(bevy_camera_policy_deactivate);
CPHOST_ALIAS(bevy_camera_policy_update);
CPHOST_ALIAS(bevy_camera_looks_activate);
CPHOST_ALIAS(bevy_camera_looks_deactivate);
CPHOST_ALIAS(bevy_camera_looks_update);
CPHOST_ALIAS(bevy_classes_k30_cam_activate_2);
CPHOST_ALIAS(bevy_classes_k30_cam_deactivate_2);
CPHOST_ALIAS(bevy_classes_k30_cam_update);
CPHOST_ALIAS(bevy_classes_k30_cam_reset);
CPHOST_ALIAS(ActivateCplook);
CPHOST_ALIAS(DeactivateCplook);
CPHOST_ALIAS(UpdateCplook);
CPHOST_ALIAS(bevy_camera_looks_reset);
CPHOST_ALIAS(ActivateCplookat);
CPHOST_ALIAS(UpdateCplookat);
CPHOST_ALIAS(ActivateFollowCameraController);
CPHOST_ALIAS(DeactivateFollowCameraController);
CPHOST_ALIAS(ResetFollowCameraController);
CPHOST_ALIAS(bevy_classes_k30_cam_activate);
CPHOST_ALIAS(bevy_classes_k30_cam_deactivate);
CPHOST_ALIAS(CplcyCamobj_Update);

/* the seven slots of the base CPLCY (retail's D_002CD528); each is a function body that follows `virtual void Name(args)` */
#define CPHOST_CPLCY_DESTRUCT { host_CPLCY_Destruct_thunk(this, 0, 0); }
#define CPHOST_CPLCY_ACTIVATE { host_ActivateCplcy(this, pso, pv); }
#define CPHOST_CPLCY_DEACTIVATE { host_DeactivateCplcy(this, pso, pv); }
#define CPHOST_CPLCY_SET { host_SetCplcy(this, 0, 0); }
#define CPHOST_CPLCY_REVOKE { host_RevokeCplcy(this, pv, 0); }
#define CPHOST_CPLCY_UPDATE { host_UpdateCplcy_thunk(this, pcpdefi, pjoy); }
#define CPHOST_CPLCY_RESET { host_ResetCplcy(this, 0, 0); }

/* a derived class's overrides: the destructor, activate, deactivate and update its table names (the argument names are the base's) */
#define CPHOST_OVERRIDES(destruct, activate, deactivate, update)                                                         \
    virtual void Destruct() { host_##destruct(this, 0, 0); }                                                             \
    virtual void Activate(SO *pso, void *pv) { host_##activate(this, pso, pv); }                                         \
    virtual void Deactivate(SO *pso, void *pv) { host_##deactivate(this, pso, pv); }                                     \
    virtual void Update(CPDEFI *pcpdefi, JOY *pjoy) { host_##update(this, pcpdefi, pjoy); }

#define CPHOST_SLOTS_CPATTACH CPHOST_OVERRIDES(CPLCY_Destruct, ActivateCpattach, DeactivateCplcy, UpdateCpattach)
#define CPHOST_SLOTS_CPPOLICY CPHOST_OVERRIDES(CPLCY_Destruct, bevy_camera_policy_activate, bevy_camera_policy_deactivate, bevy_camera_policy_update)
#define CPHOST_SLOTS_CPCLOSE CPHOST_OVERRIDES(CPLCY_Destruct, bevy_camera_looks_activate, bevy_camera_looks_deactivate, bevy_camera_looks_update)
#define CPHOST_SLOTS_K30CAM                                                                                              \
    CPHOST_OVERRIDES(CPLCY_Destruct, bevy_classes_k30_cam_activate_2, bevy_classes_k30_cam_deactivate_2, bevy_classes_k30_cam_update) \
    virtual void Reset() { host_bevy_classes_k30_cam_reset(this, 0, 0); }
#define CPHOST_SLOTS_CPLOOK                                                                                              \
    CPHOST_OVERRIDES(CPLCY_Destruct, ActivateCplook, DeactivateCplook, UpdateCplook)                                     \
    virtual void Reset() { host_bevy_camera_looks_reset(this, 0, 0); }
#define CPHOST_SLOTS_CPLOOKAT CPHOST_OVERRIDES(CPLCY_Destruct, ActivateCplookat, DeactivateCplcy, UpdateCplookat)
#define CPHOST_SLOTS_CPLCYCAMOBJ CPHOST_OVERRIDES(CPLCY_Destruct, bevy_classes_k30_cam_activate, bevy_classes_k30_cam_deactivate, CplcyCamobj_Update)
/* CPTN: its own destructor, activate and deactivate; Update stays the trapping default (see above) */
#define CPHOST_SLOTS_CPTN                                                                                                \
    virtual void Destruct() { host_ResetFollowCameraController(this, 0, 0); }                                                 \
    virtual void Activate(SO *pso, void *pv) { host_ActivateFollowCameraController(this, pso, pv); }                            \
    virtual void Deactivate(SO *pso, void *pv) { host_DeactivateFollowCameraController(this, pso, pv); }
#endif
