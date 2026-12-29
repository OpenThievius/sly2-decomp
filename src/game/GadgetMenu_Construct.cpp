#include "types.h"
#include "menu.h"
#ifdef __mips__
struct MenuVtable;

extern "C" {
MENUVIEW *Menu_Construct(MENUVIEW *);
void GadgetMenu_InitPage(MENUVIEW *);
extern struct MenuVtable g_vtableGadgetMenu;

MENUVIEW *GadgetMenu_Construct(MENUVIEW *menu) {
    Menu_Construct(menu);
    menu->vtable = &g_vtableGadgetMenu;
    GadgetMenu_InitPage(menu);
    return menu;
}
}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
#include "gadgetmenu.h"
extern "C" {
MENU *Menu_Construct(MENU *);
void GadgetMenu_Update(GADGETMENU *);
void Menu_PostLoad(MENU *);
void GadgetMenu_Reset(MENU *menu);
void GadgetMenu_InitPage(GADGETMENU *);
}

/* A host's GadgetMenu: a real class, so that the compiler emits its vtable. The class does not override
   GadgetMenu_SetDirection's slot, so MENU's trapping default stands in for it. */
struct GADGETMENUHOST : GADGETMENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { GadgetMenu_Update(this); }
    virtual void Slot12() { Menu_PostLoad(this); }
    virtual void Slot13() { GadgetMenu_Reset(this); }
};

extern "C" MENU *GadgetMenu_Construct(MENU *menu) {
    GADGETMENUHOST *pmenu = new (menu) GADGETMENUHOST;
    Menu_Construct(pmenu);
    GadgetMenu_InitPage(pmenu);
    return pmenu;
}
#endif
