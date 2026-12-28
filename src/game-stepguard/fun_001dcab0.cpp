#include "shopmenu.h"
#include "textid.h"
#include "new_161458_api.h"
#include "jobmgr.h"
#include "sw.h"
extern SHOPMENU B_003DA150;
extern SW B_003DD490;
extern JOBMGR B_002DEB30;
extern GADGETDEF D_002BCD00[];
extern LOOTROW D_002C3288[];
extern "C" const char RO_002A7A38[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" const char *PchzStringFromId(void *, int);

extern "C" void func_001DCAB0(char *pchz)
{
    if (B_003DA150.dialogKind != MENUDIALOG_None) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, B_003DA150.dialogArg));
    } else {
        switch (B_003DA150.mode) {
        case SHOPPAGE_Gadgets: {
            unsigned gadget = B_003DA150.idGadget;
            if (gadget < CGADGETDEF && D_002BCD00[gadget].sidDesc != -1) {
                int *pprice = &D_002BCD00[gadget].price;
                int coins = GetGameCoins(&B_002DEB30);
                int sidAfford = coins < *pprice ? 0xD9 + TEXT_ID_SHIFT : 0xDA + TEXT_ID_SHIFT;
                sprintf(pchz, RO_002A7A38, PchzStringFromId(&B_003DD490, D_002BCD00[gadget].sidName),
                        PchzStringFromId(&B_003DD490, D_002BCD00[gadget].sidDesc), PchzStringFromId(&B_003DD490, sidAfford));
                return;
            }
            strcpy(pchz, PchzStringFromId(&B_003DD490, 0xDC + TEXT_ID_SHIFT));
            break;
        }
        case SHOPPAGE_Loot: {
            unsigned loot = B_003DA150.idLoot;
            if (loot < CLOOTROW) {
                const char *pchzFormat = PchzStringFromId(&B_003DD490, 0xDB + TEXT_ID_SHIFT);
                sprintf(pchz, pchzFormat, D_002C3288[loot].price);
                return;
            }
            strcpy(pchz, PchzStringFromId(&B_003DD490, 0xE3 + TEXT_ID_SHIFT));
            break;
        }
        default:
            pchz[0] = 0;
            return;
        }
    }
}
