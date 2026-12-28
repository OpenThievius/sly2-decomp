#include "shopmenu.h"
extern int g_crowShop_2C35B4;
extern int g_fShopArrowsTakeRow_3DA570;

extern "C" int ShopMenu_IrowEnd(int pshop)
{
    SHOPMENU *shop = (SHOPMENU *)pshop;
    int irowEnd = shop->ifirst + g_crowShop_2C35B4;
    if (g_fShopArrowsTakeRow_3DA570 != 0) {
        irowEnd -= (shop->ifirst > 0);
        irowEnd -= (irowEnd < shop->count);
    }
    return irowEnd;
}
