#include "types.h"
#include "menu.h"
#ifdef __mips__
extern "C" {
struct MenuVtable;

MENUVIEW *Menu_Construct(MENUVIEW *);
void ShopMenu_InitPage(MENUVIEW *);
extern struct MenuVtable g_vtableShopMenu;

MENUVIEW *ShopMenu_Construct(MENUVIEW *menu) {
    Menu_Construct(menu);
    menu->oid = 0x378;
    menu->vtable = &g_vtableShopMenu;
    ShopMenu_InitPage(menu);
    return menu;
}

}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
#include "shopmenu.h"
extern "C" {
MENU *Menu_Construct(MENU *);
void ShopMenu_Update(SHOPMENU *);
void Menu_PostLoad(MENU *);
void ShopMenu_Reset(MENU *menu);
void ShopMenu_SetDirection(SHOPMENU *, int);
void ShopMenu_InitPage(SHOPMENU *);
}

/* A host's ShopMenu: a real class, its vtable emitted by the compiler (src/data holds retail's). */
struct ShopMenuHOST : SHOPMENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { ShopMenu_Update(this); }
    virtual void Slot12() { Menu_PostLoad(this); }
    virtual void Slot13() { ShopMenu_Reset(this); }
    virtual void Slot14(s32 selector) { ShopMenu_SetDirection(this, selector); }
};

extern "C" MENU *ShopMenu_Construct(MENU *menu) {
    ShopMenuHOST *pmenu = new (menu) ShopMenuHOST;
    Menu_Construct(pmenu);
    pmenu->oid = 0x378;
    ShopMenu_InitPage(pmenu);
    return pmenu;
}
#endif
