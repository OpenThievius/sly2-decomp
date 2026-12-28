#include "slotheaps.h"
#include "dl.h"
#include "splicesizes.h"
#include "basicvptr.h"
#ifndef __mips__
#include <new> /* host: placement new */
#include "menuhost.h"
#include "pausemenu.h"
#endif
extern "C" {
DL *StartupJmt__Fv(DL *);
int GadgetMenu_Construct(void *);
void *ShopMenu_Construct(void *);
void *JobMenu_Construct(void *);
void *Menu52D_Construct(void *);
void *TitleMenu_Construct(void *);
void BASIC_Destruct(void *, int);
extern DL g_gc;
extern BASICVPTR B_003D9E80;
#ifdef __mips__
extern BASICVPTR g_pausemenu;
#else
extern PAUSEMENU g_pausemenu;
#endif
extern BASICVPTR g_hudlabel;
extern char g_gadgetmenu[];
extern char g_shopmenu[];
extern char g_jobmenu[];
extern char B_003DA4F0[];
extern char g_titlemenu[];
extern char D_002D8668[];
extern char D_002D37D0[];
extern char D_002CA490[];
extern int g_cinitSlotheapPair;
extern int g_cinitSlotheapVarb;
extern int g_cinitSlotheapFrame;
extern int g_cinitSlotheapProc;
extern int g_cinitSlotheapSidebag;
extern int g_cinitSlotheapMethod;
}

#ifndef __mips__
extern "C" {
void PauseMenu_Update(PAUSEMENU *);
void func_001AF388(void);
void PauseMenu_Freeze(PAUSEMENU *, s32);
void PauseMenu_Show(PAUSEMENU *);
void PauseMenu_Hide(PAUSEMENU *);
}

/* A host's pause menu: a real class, its vtable emitted by the compiler (src/data holds retail's). */
struct PAUSEMENUHOST : PAUSEMENU {
    HOST_BASIC_SLOTS
    virtual void Update() { PauseMenu_Update(this); }
    virtual void Slot8() { func_001AF388(); }
    virtual void Freeze(s32 fResetNav) { PauseMenu_Freeze(this, fResetNav); }
    virtual void Slot10() { PauseMenu_Show(this); }
    virtual void Slot11() { PauseMenu_Hide(this); }
};
#endif

extern "C" void StaticInitMenus(int init, int priority)
{
    if (priority != 0xFFFF)
        return;
    if (init != 0) {
        StartupJmt__Fv(&g_gc);
        B_003D9E80.vtable = D_002D8668;
#ifdef __mips__
        g_pausemenu.vtable = D_002D37D0;
#endif
        g_hudlabel.vtable = D_002CA490;
        B_003D9E80.pframe = 0;
#ifdef __mips__
        g_pausemenu.pframe = 0;
#endif
        g_hudlabel.pframe = 0;
        B_003D9E80.psidebag = 0;
#ifdef __mips__
        g_pausemenu.psidebag = 0;
#else
        /* A host builds the pause menu as a real class. The other two objects are not typed yet: B_003D9E80 is a meter with two vtable halves
           (multiple inheritance) and g_hudlabel a plain BASIC; they stay unconstructed (a null vptr) rather than hold retail's table. */
        new (&g_pausemenu) PAUSEMENUHOST;
#endif
        g_hudlabel.psidebag = 0;
        GadgetMenu_Construct(g_gadgetmenu);
        ShopMenu_Construct(g_shopmenu);
        JobMenu_Construct(g_jobmenu);
        Menu52D_Construct(B_003DA4F0);
        TitleMenu_Construct(g_titlemenu);
        if (++g_cinitSlotheapPair == 1)
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        if (++g_cinitSlotheapVarb == 1)
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        if (++g_cinitSlotheapFrame == 1)
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        if (++g_cinitSlotheapProc == 1)
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        if (++g_cinitSlotheapSidebag == 1)
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        if (++g_cinitSlotheapMethod == 1)
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
    } else {
        BASIC_Destruct(g_titlemenu, 2);
        BASIC_Destruct(B_003DA4F0, 2);
        BASIC_Destruct(g_jobmenu, 2);
        BASIC_Destruct(g_shopmenu, 2);
        BASIC_Destruct(g_gadgetmenu, 2);
        BASIC_Destruct(&g_hudlabel, 2);
        BASIC_Destruct(&g_pausemenu, 2);
        BASIC_Destruct(&B_003D9E80, 2);
    }
}
