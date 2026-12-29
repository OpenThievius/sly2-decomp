// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcardmenu.h"

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NONE = -1
};

#ifdef __mips__
extern "C" {
struct MENU;
MENU *Menu_Construct(MENU *menu);
void Menu_ResetState(MEMCARDMENU *);
extern int g_vtableMemcardMenu;

MEMCARDMENU *MemcardMenu_Construct(MEMCARDMENU *menu) {
    Menu_Construct(menu);
    ((MENUVIEW *)menu)->vtable = &g_vtableMemcardMenu; /* the class's vtable replaces the base class's */
    menu->oid = 0x52C;
    menu->state = CARD_PROMPT_NONE;
    Menu_ResetState(menu);
    return menu;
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

/* A host's MemcardMenu: a real class, its vtable emitted by the compiler (src/data holds retail's, g_vtableMemcardMenu). */
struct MEMCARDMENUHOST : MEMCARDMENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { MemcardMenu_Update(this); }
    virtual void Slot12() { MemcardMenu_PostLoad(this); }
    virtual void Slot13() { MemcardMenu_Reset(this); }
    virtual void Slot14(s32 selector) { MemcardMenu_SetDir(this, selector); }
};

extern "C" MENU *MemcardMenu_Construct(MENU *menu) {
    MEMCARDMENUHOST *cardMenu = new (menu) MEMCARDMENUHOST;
    Menu_Construct(cardMenu);
    cardMenu->oid = 0x52C;
    cardMenu->state = -1; /* CARD_PROMPT_NONE; tests/test_reports.py builds this branch on its own */
    Menu_ResetState(cardMenu);
    return cardMenu;
}
#endif
