#include "gadgetmenu.h"
#include "shopmenu.h"
#include "textid.h"
extern GADGETMENU g_gadgetmenu;
#include "sw.h"
extern SW g_sw;
extern GADGETDEF g_agadgetdef[];
extern const char *g_apchzGadgetSlotLabel[];
extern "C" const char RO_002A7A10[];
extern "C" const char RO_002A7A18[];
extern "C" const char RO_002A7A28[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
struct PO;
extern "C" PO *PpoSwFocusBase(SW *psw);
extern "C" int IslotJtGadget(JT *self, int gadget);
extern "C" char *PchzStringFromId(SW *psw, int id);

extern "C" void GetGadgetMenuText(char *pchz)
{
    char achzHint[0x100];
    const char *pchzDesc;
    if (g_gadgetmenu.dialogKind != MENUDIALOG_None) {
        strcpy(pchz, PchzStringFromId(&g_sw, g_gadgetmenu.dialogArg));
        return;
    }
    if (g_gadgetmenu.gadget == -1) {
        strcpy(pchz, PchzStringFromId(&g_sw, 0xDD + TEXT_ID_SHIFT));
        return;
    }
    GADGETMENUENTRY *pgme = GadgetMenu_PgmeFind(&g_gadgetmenu, g_gadgetmenu.gadget);
    int islot = IslotJtGadget((JT *)PpoSwFocusBase(&g_sw), g_gadgetmenu.gadget);
    if ((pgme->flags & GADGETMENUFLAG_Equippable) != 0 && islot < 0) {
        strcpy(achzHint, PchzStringFromId(&g_sw, 0xE1 + TEXT_ID_SHIFT));
        pchzDesc = RO_002A7A10;
    } else {
        const char *pchzSlot;
        if (islot >= 0)
            pchzSlot = g_apchzGadgetSlotLabel[islot];
        else
            pchzSlot = RO_002A7A10;
        sprintf(achzHint, PchzStringFromId(&g_sw, g_agadgetdef[g_gadgetmenu.gadget].sidHint), pchzSlot, pchzSlot, pchzSlot);
        pchzDesc = PchzStringFromId(&g_sw, g_agadgetdef[g_gadgetmenu.gadget].sidDesc);
    }
    sprintf(pchz, RO_002A7A18, PchzStringFromId(&g_sw, g_agadgetdef[g_gadgetmenu.gadget].sidName),
            *(u8 *)pchzDesc ? RO_002A7A28 : RO_002A7A10, pchzDesc, achzHint);
}
