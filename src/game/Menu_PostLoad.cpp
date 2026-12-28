#include "menu.h"
#include "sw.h"

extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern SW g_sw;
void Menu_PostLoad(MENU *menu) {
    menu->pblot = (BLOT *)PloFindSwObject_thunk(&g_sw, 5, menu->oid, 0);
}
}
