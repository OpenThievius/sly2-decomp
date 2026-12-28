#include "shopmenu.h"
#include "textid.h"
#include "new_161458_api.h"
#include "jobmgr.h"
#include "sw.h"
extern SHOPMENU g_shopmenu;
extern SW g_sw;
extern JOBMGR g_jobmgr;
extern GADGETDEF g_agadgetdef[];
extern LOOTROW g_alootrow[];
extern "C" const char RO_002A7A38[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" const char *PchzStringFromId(void *, int);

extern "C" void func_001DCAB0(char *pchz)
{
    if (g_shopmenu.dialogKind != MENUDIALOG_None) {
        strcpy(pchz, PchzStringFromId(&g_sw, g_shopmenu.dialogArg));
    } else {
        switch (g_shopmenu.mode) {
        case SHOPPAGE_Gadgets: {
            unsigned gadget = g_shopmenu.idGadget;
            if (gadget < CGADGETDEF && g_agadgetdef[gadget].sidDesc != -1) {
                int *pprice = &g_agadgetdef[gadget].price;
                int coins = GetGameCoins(&g_jobmgr);
                int sidAfford = coins < *pprice ? 0xD9 + TEXT_ID_SHIFT : 0xDA + TEXT_ID_SHIFT;
                sprintf(pchz, RO_002A7A38, PchzStringFromId(&g_sw, g_agadgetdef[gadget].sidName),
                        PchzStringFromId(&g_sw, g_agadgetdef[gadget].sidDesc), PchzStringFromId(&g_sw, sidAfford));
                return;
            }
            strcpy(pchz, PchzStringFromId(&g_sw, 0xDC + TEXT_ID_SHIFT));
            break;
        }
        case SHOPPAGE_Loot: {
            unsigned loot = g_shopmenu.idLoot;
            if (loot < CLOOTROW) {
                const char *pchzFormat = PchzStringFromId(&g_sw, 0xDB + TEXT_ID_SHIFT);
                sprintf(pchz, pchzFormat, g_alootrow[loot].price);
                return;
            }
            strcpy(pchz, PchzStringFromId(&g_sw, 0xE3 + TEXT_ID_SHIFT));
            break;
        }
        default:
            pchz[0] = 0;
            return;
        }
    }
}
