/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The base LO's slots, for a host (off __mips__). Retail's vtable of an LO class (D_002D3540 for the LO itself, D_002CF058 for FADE) is a table of retail
   function addresses; a host's class has the compiler's own vtable, so a host class that derives from LO lists LOHOST_SLOTS and the compiler emits one
   whose every slot calls the function retail's table holds at that index, with the object as its first argument and the virtual's own arguments after it.
   FADE's table differs from the LO's at four slots only (6 the class-info getter, 7 Init, 16 Update, 19 draw): LOHOST_SLOTS takes the retail names of
   those four. A class whose table differs elsewhere gets another parameter, or its own override after the macro.

   Retail's functions keep their names and are reached through an alias bound by an asm label (SLY2_ASM_LABEL, so macOS's underscore is right), as in
   cmhost.h. Several retail slot functions are empty (`jr ra`): the host's empty bodies take no argument and ignore the extras. LO_SetCloneId is a draft
   in nonmatching/ (staging takes it from there). C++ only; MIPS builds keep storing retail's table by hand. */
#ifndef SLY2_LOHOST_H
#define SLY2_LOHOST_H
#ifdef __mips__
#error "lohost.h is for a host build: a MIPS build stores retail's vtable by hand"
#endif
#include "lo.h"
#include "asmlabel.h"

struct MATRIX4;

#define LOHOST_ALIAS(ret, retail, ...) extern "C" ret host_lo_##retail(__VA_ARGS__) SLY2_ASM_LABEL(#retail)

/* slots 1 to 5, 8 to 15, 17, 18, 20 to 48: the functions every LO-derived table shares */
LOHOST_ALIAS(void, OnLoAdd__FP2LO, void *);
LOHOST_ALIAS(void, func_00132B08, void *);
LOHOST_ALIAS(void, HandleLoSpliceEvent, void *, int, int, int, sptr, sptr);
LOHOST_ALIAS(void, PostLoMessage, void *, int, void *);
LOHOST_ALIAS(void, HandleLoMessage, void *, int, void *);
LOHOST_ALIAS(void, AddLo, void *);
LOHOST_ALIAS(void, RemoveLo, void *);
LOHOST_ALIAS(void, SetLoParent, void *, void *, void *, int);
LOHOST_ALIAS(void, AddLoHierarchy, void *);
LOHOST_ALIAS(void, RemoveLoHierarchy, void *);
LOHOST_ALIAS(void, func_001A5B80, void *, void *, void *);
LOHOST_ALIAS(void, LoadLoFromBrx, void *, CBinaryInputStream *);
LOHOST_ALIAS(void, PostLoLoad, void *);
LOHOST_ALIAS(void, func_001A5E80, void *);
LOHOST_ALIAS(void, func_0022FBD8, void *);
LOHOST_ALIAS(void, func_001A5EE0, void *, void *, float, float, void *);
LOHOST_ALIAS(void, func_001A6E80, void *, int);
LOHOST_ALIAS(void, RemoveAloHierarchy, void *);
LOHOST_ALIAS(void, func_001A6178, void *);
LOHOST_ALIAS(void, func_00210330, void *);
LOHOST_ALIAS(void, LO_SetCloneId, void *, u32, int);
LOHOST_ALIAS(void, func_001CB4E0, void *, void *);
LOHOST_ALIAS(void, func_001CB5C8, void *, void *);
LOHOST_ALIAS(int, CReturnZeroLo, void *, LO ***);
LOHOST_ALIAS(void, func_001A6110, void *, QW);
LOHOST_ALIAS(void, func_001A6118, void *, void *);
LOHOST_ALIAS(MATRIX4 *, LO_PmatWorld, void *);
LOHOST_ALIAS(void *, func_001A6B30, void *, void *);
LOHOST_ALIAS(QW, func_001A6120, void *);
LOHOST_ALIAS(QW, func_001A6138, void *);
LOHOST_ALIAS(void, func_001A6130, void *, QW);
LOHOST_ALIAS(void, func_001A6148, void *, QW);
LOHOST_ALIAS(void, bevy_world_loads_b5_apply_xform, void *, void *);
LOHOST_ALIAS(void, SetLoPosMatFromLo, void *, void *);
LOHOST_ALIAS(void, SetLoPosMatFromXf, void *, void *);
LOHOST_ALIAS(void, CloneLoVirtual, void *, void *);
LOHOST_ALIAS(void, CLo_Clone, void *, void *);
LOHOST_ALIAS(void, func_001A6C48, void *, float);
LOHOST_ALIAS(unsigned, FReturnFalseLo, void *, int);
LOHOST_ALIAS(void, func_001A6EF0, void *, int);
LOHOST_ALIAS(void, func_001A6EF8, void *, int);
LOHOST_ALIAS(void, func_001A6DC0, void *, int);
LOHOST_ALIAS(void, SetLoGrfField, void *, u32);
LOHOST_ALIAS(void, ClearLoGrfField, void *, u32);

/* the four slots a class's table may fill itself, by retail name: the LO's own are func_00113A30, InitLo, UpdateLo, func_001A5ED8 */
LOHOST_ALIAS(CLASSINFO *, func_00113A30, void *);
LOHOST_ALIAS(void, InitLo, void *);
LOHOST_ALIAS(void, UpdateLo, void *);
LOHOST_ALIAS(void, func_001A5ED8, void *);

#define LOHOST_SLOTS(slot6, slot7, slot16, slot19)                                                                       \
    virtual void OnAdd() { host_lo_OnLoAdd__FP2LO(this); }                                                               \
    virtual void Slot2() { host_lo_func_00132B08(this); }                                                                \
    virtual void HandleSpliceEvent(int event, int argument0, int argument1, sptr argument2, sptr argument3)             \
    {                                                                                                                    \
        host_lo_HandleLoSpliceEvent(this, event, argument0, argument1, argument2, argument3);                            \
    }                                                                                                                    \
    virtual void PostMessage(int msgid, void *pv) { host_lo_PostLoMessage(this, msgid, pv); }                            \
    virtual void HandleMessage(int msgid, void *pv) { host_lo_HandleLoMessage(this, msgid, pv); }                        \
    virtual CLASSINFO *Slot6() { return host_lo_##slot6(this); }                                                         \
    virtual void Init() { host_lo_##slot7(this); }                                                                       \
    virtual void Add() { host_lo_AddLo(this); }                                                                          \
    virtual void Remove() { host_lo_RemoveLo(this); }                                                                    \
    virtual void SetParent(LO *ploParent, void *pv, int grf) { host_lo_SetLoParent(this, ploParent, pv, grf); }          \
    virtual void AddHierarchy() { host_lo_AddLoHierarchy(this); }                                                        \
    virtual void RemoveHierarchy() { host_lo_RemoveLoHierarchy(this); }                                                  \
    virtual void Slot13(LO *plo, SO *psoOldParent) { host_lo_func_001A5B80(this, plo, psoOldParent); }                   \
    virtual void LoadFromBrx(CBinaryInputStream *pbis) { host_lo_LoadLoFromBrx(this, pbis); }                                                          \
    virtual void PostLoad() { host_lo_PostLoLoad(this); }                                                                \
    virtual void Update() { host_lo_##slot16(this); }                                                                    \
    virtual void ProjectTransform() { host_lo_func_001A5E80(this); }                                                     \
    virtual void UpdateXfWorldHierarchy() { host_lo_func_0022FBD8(this); }                                               \
    virtual void Slot19() { host_lo_##slot19(this); }                                                                    \
    virtual void Slot20(void *pcm, float uAlpha, float uAlphaOther, RO *pro) { host_lo_func_001A5EE0(this, pcm, uAlpha, uAlphaOther, pro); } \
    virtual void Slot21(int arg) { host_lo_func_001A6E80(this, arg); }                                                   \
    virtual void RemoveAloHierarchy() { host_lo_RemoveAloHierarchy(this); }                                              \
    virtual void Slot23() { host_lo_func_001A6178(this); }                                                               \
    virtual void Slot24() { host_lo_func_00210330(this); }                                                               \
    virtual void SetCloneId(u32 cloneid, int grf) { host_lo_LO_SetCloneId(this, cloneid, grf); }                         \
    virtual void Slot26(void *pv) { host_lo_func_001CB4E0(this, pv); }                                                   \
    virtual void Slot27(void *pv) { host_lo_func_001CB5C8(this, pv); }                                                   \
    virtual int CReturnZero(LO ***papalo) { return host_lo_CReturnZeroLo(this, papalo); }                                \
    virtual void TranslateToPos(QW pos) { host_lo_func_001A6110(this, pos); }                                            \
    virtual void Slot30(void *pv) { host_lo_func_001A6118(this, pv); }                                                   \
    virtual MATRIX4 *PmatWorld() { return host_lo_LO_PmatWorld(this); }                                                  \
    virtual void *Slot32(void *pmat) { return host_lo_func_001A6B30(this, pmat); }                                       \
    virtual QW GetVelocityVec() { return host_lo_func_001A6120(this); }                                                  \
    virtual QW Slot34() { return host_lo_func_001A6138(this); }                                                          \
    virtual void Slot35(QW vec) { host_lo_func_001A6130(this, vec); }                                                    \
    virtual void Slot36(QW vec) { host_lo_func_001A6148(this, vec); }                                                    \
    virtual void Slot37(void *pmat) { host_lo_bevy_world_loads_b5_apply_xform(this, pmat); }                             \
    virtual void SetPosMatFromLo(LO *plo) { host_lo_SetLoPosMatFromLo(this, plo); }                                      \
    virtual void SetPosMatFromXf(XF *pxf) { host_lo_SetLoPosMatFromXf(this, pxf); }                                             \
    virtual void CloneVirtual(LO *ploSource) { host_lo_CloneLoVirtual(this, ploSource); }                                \
    virtual void Slot41(SO *psoSource) { host_lo_CLo_Clone(this, psoSource); }                                           \
    virtual void Slot42(float value) { host_lo_func_001A6C48(this, value); }                                             \
    virtual unsigned FReturnFalse(int ipart) { return host_lo_FReturnFalseLo(this, ipart); }                             \
    virtual void Slot44(int ipart) { host_lo_func_001A6EF0(this, ipart); }                                               \
    virtual void Slot45(int ipart) { host_lo_func_001A6EF8(this, ipart); }                                               \
    virtual void Slot46(int grf) { host_lo_func_001A6DC0(this, grf); }                                                   \
    virtual void SetGrfField(u32 grf) { host_lo_SetLoGrfField(this, grf); }                                              \
    virtual void ClearGrfField(u32 grf) { host_lo_ClearLoGrfField(this, grf); }

/* FADE's (D_002CF058): func_00114150, InitFade, UpdateFade and DrawFade at the four free slots */
LOHOST_ALIAS(CLASSINFO *, func_00114150, void *);
LOHOST_ALIAS(void, InitFade, void *);
LOHOST_ALIAS(void, UpdateFade, void *);
LOHOST_ALIAS(void, DrawFade, void *);
#define LOHOST_SLOTS_FADE LOHOST_SLOTS(func_00114150, InitFade, UpdateFade, DrawFade)

#endif
