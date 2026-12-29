#include "types.h"
#include "menu.h"
#ifdef __mips__
extern "C" {
struct MenuVtable;

MENUVIEW *Menu_Construct(MENUVIEW *);
void Menu_ResetState(MENUVIEW *);
extern struct MenuVtable g_vtableTitleMenu;

MENUVIEW *TitleMenu_Construct(MENUVIEW *menu) {
    Menu_Construct(menu);
    menu->oid = 0x5D2;
    menu->vtable = &g_vtableTitleMenu;
    Menu_ResetState(menu);
    return menu;
}

}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
extern "C" {
MENU *Menu_Construct(MENU *);
void Menu_PostLoad(MENU *);
void Menu_Reset(MENU *);
void TitleMenu_SetDirection(MENU *, s32);
void Menu_ResetState(MENU *);
}
extern "C" void TitleMenu_Update(MENU *);

/* A host's TitleMenu: a real class, its vtable emitted by the compiler (src/data holds retail's). TitleMenu_Update still reads the memory card and
   pause menus through the flat PAUSEMENU, which a host cannot use until that class is typed. */
struct TitleMenuHOST : MENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { TitleMenu_Update(this); }
    virtual void Slot12() { Menu_PostLoad(this); }
    virtual void Slot13() { Menu_Reset(this); }
    virtual void Slot14(s32 selector) { TitleMenu_SetDirection(this, selector); }
};

extern "C" MENU *TitleMenu_Construct(MENU *menu) {
    TitleMenuHOST *pmenu = new (menu) TitleMenuHOST;
    Menu_Construct(pmenu);
    pmenu->oid = 0x5D2;
    Menu_ResetState(pmenu);
    return pmenu;
}
#endif
