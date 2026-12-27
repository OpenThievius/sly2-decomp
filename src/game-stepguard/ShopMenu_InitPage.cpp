#include "clock.h"
#include "shopmenu.h"
extern "C" {
void ShopMenu_InitPage(SHOPMENU *page) {
    page->mode = SHOPPAGE_None;
    page->tPage = g_2dded0.tReal;
    page->labelDialog = -1;
    page->labelUp = -1;
    page->labelDown = -1;
    for (u32 irow = 0; irow < CSHOPROW; irow++) {
        page->arow[irow].id = -1;
        page->arow[irow].label = -1;
    }
}
}
