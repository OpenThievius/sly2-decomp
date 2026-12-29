/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The slots every menu shares, for a host (off __mips__): retail's vtable of each menu (g_vtableBusyMenu busy, g_vtableShopMenu shop, g_vtableJobMenu job, D_002D83E8 the 0x52D
   menu...) holds the same functions at slots 1 to 6 and 8 to 11 and its own at 7 (Update), 12 (PostLoad), 13 (Reset) and 14 (SetDirection). A host class that
   derives from a menu lists HOST_MENU_SHARED_SLOTS and overrides those four; the compiler emits its vtable, and each slot calls the retail function at that index
   with the object as `this`. The functions keep retail's names. C++ only; MIPS builds keep storing retail's table by hand. */
#ifndef SLY2_MENUHOST_H
#define SLY2_MENUHOST_H
#ifdef __mips__
#error "menuhost.h is for a host build: a MIPS build stores retail's vtable by hand"
#endif
#include "menu.h"

struct CLASSINFO;
extern "C" {
void OnLoAdd__FP2LO(void);
void func_00132B08(void);
void PostScriptMessage(void *, unsigned, s32, int, void *, void *);
void HandleLoMessage(struct LO *plo, int msgid, void *pv);
CLASSINFO *PclassinfoBasic(void);
void func_001D9878(void);
void func_001D98A8(void);
void CGc_PushScreen(void *);
void CGc_PopScreen(void *);
}
extern "C" void PostLoMessage(LO *, int, void *);

/* slots 1 to 6, which every BASIC-derived object's retail table starts with (a menu's slot 6 is PclassinfoBasic; a plain BASIC's is func_001143B0) */
#define HOST_BASIC_SLOTS                                                                                                 \
    virtual void OnAdd() { OnLoAdd__FP2LO(); }                                                                           \
    virtual void Slot2() { func_00132B08(); }                                                                            \
    virtual void HandleSpliceEvent(int event, int argument0, int argument1, sptr argument2, sptr argument3)             \
    {                                                                                                                    \
        PostScriptMessage(this, (unsigned)event, argument0, argument1, (void *)argument2, (void *)argument3);           \
    }                                                                                                                    \
    virtual void PostMessage(int msgid, void *pv) { PostLoMessage((LO *)this, msgid, pv); }                              \
    virtual void HandleMessage(int msgid, void *pv) { HandleLoMessage((LO *)this, msgid, pv); }                          \
    virtual CLASSINFO *Slot6() { return PclassinfoBasic(); }

/* a MENU's: the six above and slots 8 to 11 */
#define HOST_MENU_SHARED_SLOTS                                                                                           \
    HOST_BASIC_SLOTS                                                                                                     \
    virtual void Slot8() { func_001D9878(); }                                                                            \
    virtual void SetFocus(int, MENU *) { func_001D98A8(); }                                                  \
    virtual void Slot10() { CGc_PushScreen(this); }                                                                      \
    virtual void Slot11() { CGc_PopScreen(this); }

#endif
