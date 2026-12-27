#include "menu.h"
#include "sw.h"

extern "C" {
void *PloFindSwObject_thunk(SW *, s32, s32, s32);
extern SW B_003DD490;
void Menu_PostLoad(MENU *menu) {
    menu->pblot = (BLOT *)PloFindSwObject_thunk(&B_003DD490, 5, menu->oid, 0);
}
}
