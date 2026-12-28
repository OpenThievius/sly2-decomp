#include "shopmenu.h"
#include "blot.h"
#include "clock.h"
#include "sw.h"
struct AMB;
struct LO;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
void SetClockRate(CLOCK *, int, float);
void SetHandsOff(SW *psw, int grf);
void ClearHandsOff(SW *psw, int grf);
void SetBlotState(BLOT *, int);
void SetWantedBlotState(BLOT *, int);
AMB *NewEmitter(int);
extern SW B_003DD490;
}

extern "C" void ShopMenu_SetPage(SHOPMENU *shop, int page)
{
    if (!shop->pblot)
        page = SHOPPAGE_None;
    if (page == shop->mode)
        return;
    if (shop->mode == SHOPPAGE_None) {
        SetClockRate(&g_2dded0, 0, 0.0f);
        SetHandsOff(&B_003DD490, 0);
        shop->Slot10();
        SetBlotState(shop->pblot, BLOT_STATE_HIDDEN);
    }
    int pagePrev = shop->mode;
    shop->mode = page;
    shop->tPage = g_2dded0.tReal;
    switch (page) {
    case SHOPPAGE_None: {
        shop->pblot->Hide();
        SetClockRate(&g_2dded0, 0, 1.0f);
        ClearHandsOff(&B_003DD490, 0);
        shop->Slot11();
        if (shop->pblot->blots > BLOT_STATE_RELEASED)
            SetWantedBlotState(shop->pblot, WANTED_BLOT_HIDDEN);
        shop->labelDialog = -1;
        shop->labelUp = -1;
        shop->labelDown = -1;
        break;
    }
    case SHOPPAGE_Gadgets: {
        shop->pblot->labelAppear = 0x4D4;
        shop->pblot->labelVisible = 0x4D5;
        shop->pblot->labelDisappear = 0x4D6;
        if (pagePrev == SHOPPAGE_Loot) {
            SetBlotState(shop->pblot, BLOT_STATE_HIDDEN);
            SetBlotState(shop->pblot, BLOT_STATE_VISIBLE);
        } else {
            SetWantedBlotState(shop->pblot, WANTED_BLOT_VISIBLE);
        }
        SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        break;
    }
    case SHOPPAGE_Loot: {
        shop->pblot->labelAppear = 0x49B;
        shop->pblot->labelVisible = 0x49C;
        shop->pblot->labelDisappear = 0x49D;
        if (pagePrev == SHOPPAGE_Gadgets) {
            SetBlotState(shop->pblot, BLOT_STATE_HIDDEN);
            SetBlotState(shop->pblot, BLOT_STATE_VISIBLE);
        } else {
            SetWantedBlotState(shop->pblot, WANTED_BLOT_VISIBLE);
        }
        SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        break;
    }
    }
    ShopMenu_BuildList(shop);
    ShopMenu_Select(shop, 0);
    shop->Slot14(-1);
}
