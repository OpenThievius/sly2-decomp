#include "types.h"
#include "menu.h"
#ifdef __mips__
extern "C" {
struct MenuVtable;

MENUVIEW *Menu_Construct(MENUVIEW *);
void JobMenu_InitPage(MENUVIEW *);
extern struct MenuVtable g_vtableJobMenu;

MENUVIEW *JobMenu_Construct(MENUVIEW *menu) {
    Menu_Construct(menu);
    menu->oid = 0x4E0;
    menu->vtable = &g_vtableJobMenu;
    JobMenu_InitPage(menu);
    return menu;
}

}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
#include "jobmenu.h"
extern "C" {
MENU *Menu_Construct(MENU *);

void JobMenu_PostLoad(JOBMENU *);
void JobMenu_Reset(MENU *menu);
void JobMenu_SetDirection(JOBMENU *, int);
void JobMenu_InitPage(JOBMENU *);
}
extern "C" void JobMenu_Update(JOBMENU *);

/* A host's JobMenu: a real class, its vtable emitted by the compiler (src/data holds retail's). */
struct JobMenuHOST : JOBMENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { JobMenu_Update(this); }
    virtual void Slot12() { JobMenu_PostLoad(this); }
    virtual void Slot13() { JobMenu_Reset(this); }
    virtual void Slot14(s32 selector) { JobMenu_SetDirection(this, selector); }
};

extern "C" MENU *JobMenu_Construct(MENU *menu) {
    JobMenuHOST *pmenu = new (menu) JobMenuHOST;
    Menu_Construct(pmenu);
    pmenu->oid = 0x4E0;
    JobMenu_InitPage(pmenu);
    return pmenu;
}
#endif
