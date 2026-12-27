#include "dl.h"
#include "splicesizes.h"
#include "basicvptr.h"
#ifndef __mips__
#include <new> /* host: placement new */
#include "menuhost.h"
#include "pausemenu.h"
#endif
struct SLOTHEAP;
SLOTHEAP *CreateSlotheapSwAlign(SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
extern "C" {
DL *StartupJmt__Fv(DL *);
int GadgetMenu_Construct(void *);
void *ShopMenu_Construct(void *);
void *JobMenu_Construct(void *);
void *func_001DD648(void *);
void *TitleMenu_Construct(void *);
void BASIC_Destruct(void *, int);
extern DL B_003D9E70;
extern BASICVPTR B_003D9E80;
#ifdef __mips__
extern BASICVPTR B_003D9ED0;
#else
extern PAUSEMENU B_003D9ED0;
#endif
extern BASICVPTR B_003DA0C0;
extern char B_003DA0F0[];
extern char B_003DA150[];
extern char B_003DA3C0[];
extern char B_003DA4F0[];
extern char B_003DA530[];
extern char D_002D8668[];
extern char D_002D37D0[];
extern char D_002CA490[];
extern int B_002DD2E0;
extern int B_002DD2E4;
extern int B_002DD2E8;
extern int B_002DD2EC;
extern int B_002DD2F0;
extern int B_002DD2F4;
extern char B_004520A8[];
extern char B_004520D0[];
extern char B_004520F8[];
extern char B_00452120[];
extern char B_00452148[];
extern char B_00452170[];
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

void StaticInitMenus(int init, int priority)
{
    if (priority != 0xFFFF)
        return;
    if (init != 0) {
        StartupJmt__Fv(&B_003D9E70);
        B_003D9E80.vtable = D_002D8668;
#ifdef __mips__
        B_003D9ED0.vtable = D_002D37D0;
#endif
        B_003DA0C0.vtable = D_002CA490;
        B_003D9E80.pframe = 0;
#ifdef __mips__
        B_003D9ED0.pframe = 0;
#endif
        B_003DA0C0.pframe = 0;
        B_003D9E80.psidebag = 0;
#ifdef __mips__
        B_003D9ED0.psidebag = 0;
#else
        /* A host builds the pause menu as a real class. The other two objects are not typed yet: B_003D9E80 is a meter with two vtable halves
           (multiple inheritance) and B_003DA0C0 a plain BASIC; they stay unconstructed (a null vptr) rather than hold retail's table. */
        new (&B_003D9ED0) PAUSEMENUHOST;
#endif
        B_003DA0C0.psidebag = 0;
        GadgetMenu_Construct(B_003DA0F0);
        ShopMenu_Construct(B_003DA150);
        JobMenu_Construct(B_003DA3C0);
        func_001DD648(B_003DA4F0);
        TitleMenu_Construct(B_003DA530);
        if (++B_002DD2E0 == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        if (++B_002DD2E4 == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_004520D0, VARB_SIZE, 0x800, 0x10);
        if (++B_002DD2E8 == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_004520F8, FRAME_SIZE, 0x200, 0x10);
        if (++B_002DD2EC == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_00452120, PROC_SIZE, 0x800, 0x10);
        if (++B_002DD2F0 == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        if (++B_002DD2F4 == 1)
            CreateSlotheapSwAlign((SLOTHEAP *)B_00452170, METHOD_SIZE, 0x100, 0x10);
    } else {
        BASIC_Destruct(B_003DA530, 2);
        BASIC_Destruct(B_003DA4F0, 2);
        BASIC_Destruct(B_003DA3C0, 2);
        BASIC_Destruct(B_003DA150, 2);
        BASIC_Destruct(B_003DA0F0, 2);
        BASIC_Destruct(&B_003DA0C0, 2);
        BASIC_Destruct(&B_003D9ED0, 2);
        BASIC_Destruct(&B_003D9E80, 2);
    }
}
