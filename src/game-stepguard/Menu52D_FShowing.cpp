#include "menu.h"
#include "blot.h"
extern "C" bool Menu52D_FShowing(MENU *menu)
{
    BLOT *pblot = menu->pblot;
    if (pblot == 0) return false;
    if (pblot->blots != BLOT_STATE_VISIBLE) return false;
    return pblot->field_0x64 == WANTED_BLOT_VISIBLE;
}
