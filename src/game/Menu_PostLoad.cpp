#include "menu.h"
#include "sw.h"

extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern SW B_003DD490;
void Menu_PostLoad(MENU *menu) {
    menu->pblot = (BLOT *)PloFindSwObject_thunk(&B_003DD490, 5, menu->oid, 0);
}
}
