#include "gadgetmenu.h"
struct BLOT;
extern "C" void StopBlotSpriteLabel(BLOT *blot, int label);
struct BLOT;
extern "C" void PlayBlotSpriteLabel(BLOT *blot, int label);

void GadgetMenu_SelectGadget(GADGETMENU *menu, int gadget)
{
    menu->gadget = gadget;
    for (int ientry = 0; ientry < menu->cgme; ientry++) {
        GADGETMENUENTRY *pgme = &menu->agme[ientry];
        int label;
        if (pgme->id == gadget) {
            label = pgme->labels[2];
        } else if ((pgme->flags & GADGETMENUFLAG_Acquired) != 0) {
            label = pgme->labels[1];
        } else {
            label = ((pgme->flags & GADGETMENUFLAG_OnSale) != 0) ? pgme->labels[0] : -1;
        }
        if (label == pgme->labelCur)
            continue;
        if (menu->pblot != 0 && pgme->labelCur != -1)
            StopBlotSpriteLabel(menu->pblot, pgme->labelCur);
        pgme->labelCur = label;
        if (menu->pblot != 0 && label != -1)
            PlayBlotSpriteLabel(menu->pblot, label);
    }
}
