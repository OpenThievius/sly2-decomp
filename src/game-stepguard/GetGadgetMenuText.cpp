#include "gadgetmenu.h"
#include "shopmenu.h"
#include "textid.h"
extern GADGETMENU B_003DA0F0;
#include "sw.h"
extern SW B_003DD490;
extern GADGETDEF D_002BCD00[];
extern const char *D_002C3268[];
extern "C" const char RO_002A7A10[];
extern "C" const char RO_002A7A18[];
extern "C" const char RO_002A7A28[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
struct PO;
extern "C" PO *PpoSwFocusBase(SW *psw);
extern "C" int IslotJtGadget(void *, int);
extern "C" const char *PchzStringFromId(void *, int);

extern "C" void GetGadgetMenuText(char *pchz)
{
    char achzHint[0x100];
    const char *pchzDesc;
    if (B_003DA0F0.dialogKind != MENUDIALOG_None) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, B_003DA0F0.dialogArg));
        return;
    }
    if (B_003DA0F0.gadget == -1) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, 0xDD + TEXT_ID_SHIFT));
        return;
    }
    GADGETMENUENTRY *pgme = GadgetMenu_PgmeFind(&B_003DA0F0, B_003DA0F0.gadget);
    int islot = IslotJtGadget(PpoSwFocusBase(&B_003DD490), B_003DA0F0.gadget);
    if ((pgme->flags & GADGETMENUFLAG_Equippable) != 0 && islot < 0) {
        strcpy(achzHint, PchzStringFromId(&B_003DD490, 0xE1 + TEXT_ID_SHIFT));
        pchzDesc = RO_002A7A10;
    } else {
        const char *pchzSlot;
        if (islot >= 0)
            pchzSlot = D_002C3268[islot];
        else
            pchzSlot = RO_002A7A10;
        sprintf(achzHint, PchzStringFromId(&B_003DD490, D_002BCD00[B_003DA0F0.gadget].sidHint), pchzSlot, pchzSlot, pchzSlot);
        pchzDesc = PchzStringFromId(&B_003DD490, D_002BCD00[B_003DA0F0.gadget].sidDesc);
    }
    sprintf(pchz, RO_002A7A18, PchzStringFromId(&B_003DD490, D_002BCD00[B_003DA0F0.gadget].sidName),
            *(u8 *)pchzDesc ? RO_002A7A28 : RO_002A7A10, pchzDesc, achzHint);
}
