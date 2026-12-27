#include "gadgetmenu.h"

extern "C" {
s32 FGadgetAcquired(s32);
s32 FGadgetOnSale(s32);

void GadgetMenu_RefreshFlags(GADGETMENU *menu) {
    for (s32 ientry = 0; ientry < menu->cgme; ientry++) {
        GADGETMENUENTRY *pgme = &menu->agme[ientry];
        pgme->flags = (pgme->flags & ~GADGETMENUFLAG_OnSale) | ((FGadgetOnSale(pgme->id) & 1) * GADGETMENUFLAG_OnSale);
        pgme->flags = (pgme->flags & ~GADGETMENUFLAG_Acquired) | ((FGadgetAcquired(pgme->id) & 1) * GADGETMENUFLAG_Acquired);
    }
}
}
