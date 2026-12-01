#include "types.h"
#include "menu.h"

extern "C" {
struct MenuVtable;

void Menu_ResetState(MENU *);
extern struct MenuVtable D_002D85E8;

MENU *Menu_Construct(MENU *menu) {
    menu->pframe = 0;
    menu->psidebag = 0;
#ifdef __mips__
    ((MENUVIEW *)menu)->vtable = &D_002D85E8; /* retail stores the base class' table by hand; a host's compiler sets its own */
#endif
    menu->oid = -1;
    Menu_ResetState(menu);
    return menu;
}

}
