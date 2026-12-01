// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcardmenu.h"
#ifdef __mips__
extern "C" {
MEMCARDMENU *Menu_Construct(MEMCARDMENU *);
void Menu_ResetState(MEMCARDMENU *);
extern int D_002D3750;

MEMCARDMENU *MemcardMenu_Construct(MEMCARDMENU *pmenu) {
    Menu_Construct(pmenu);
    ((MENUVIEW *)pmenu)->vtable = &D_002D3750; /* retail stores the class' table over the base class' by hand */
    pmenu->oid = 0x52C;
    pmenu->state = -1;
    Menu_ResetState(pmenu);
    return pmenu;
}

}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
extern "C" {
MENU *Menu_Construct(MENU *);
void Menu_ResetState(MENU *);
void MemcardMenu_Update(MEMCARDMENU *);
void MemcardMenu_PostLoad(MEMCARDMENU *);
void MemcardMenu_Reset(MENU *);
void MemcardMenu_SetDir(MEMCARDMENU *, s32);
}

/* A host's MemcardMenu: a real class, its vtable emitted by the compiler (src/data holds retail's, D_002D3750). */
struct MEMCARDMENUHOST : MEMCARDMENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { MemcardMenu_Update(this); }
    virtual void Slot12() { MemcardMenu_PostLoad(this); }
    virtual void Slot13() { MemcardMenu_Reset(this); }
    virtual void Slot14(s32 selector) { MemcardMenu_SetDir(this, selector); }
};

extern "C" MENU *MemcardMenu_Construct(MENU *menu) {
    MEMCARDMENUHOST *pmenu = new (menu) MEMCARDMENUHOST;
    Menu_Construct(pmenu);
    pmenu->oid = 0x52C;
    pmenu->state = -1;
    Menu_ResetState(pmenu);
    return pmenu;
}
#endif
