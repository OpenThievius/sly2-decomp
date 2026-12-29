#include "types.h"
#include "menu.h"
#ifdef __mips__
extern "C" {
struct MenuVtable;

MENUVIEW *Menu_Construct(MENUVIEW *);
void Menu_ResetState(MENUVIEW *);
extern struct MenuVtable D_002D83E8;

MENUVIEW *Menu52D_Construct(MENUVIEW *menu) {
    Menu_Construct(menu);
    menu->oid = 0x52D;
    menu->vtable = &D_002D83E8;
    Menu_ResetState(menu);
    return menu;
}

}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
#include "menu.h"
extern "C" {
MENU *Menu_Construct(MENU *);
void Menu_Update(MENU *);
void Menu52D_PostLoad(MENU *);
void Menu_Reset(MENU *);
void Menu52D_SetDirection(MENU *, int);
void Menu_ResetState(MENU *);
}

/* A host's Menu52D: a real class, its vtable emitted by the compiler (src/data holds retail's). */
struct Menu52DHOST : MENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { Menu_Update(this); }
    virtual void Slot12() { Menu52D_PostLoad(this); }
    virtual void Slot13() { Menu_Reset(this); }
    virtual void Slot14(s32 selector) { Menu52D_SetDirection(this, selector); }
};

extern "C" MENU *Menu52D_Construct(MENU *menu) {
    Menu52DHOST *pmenu = new (menu) Menu52DHOST;
    Menu_Construct(pmenu);
    pmenu->oid = 0x52D;
    Menu_ResetState(pmenu);
    return pmenu;
}
#endif
