#include "gadgetmenu.h"
extern "C" GADGETMENUENTRY *GadgetMenu_PgmeFind(GADGETMENU *menu, int id)
{
    for (int ientry = 0; ientry < menu->cgme; ientry++) {
        GADGETMENUENTRY *pgme = &menu->agme[ientry];
        if (pgme->id == id)
            return pgme;
    }
    return 0;
}
