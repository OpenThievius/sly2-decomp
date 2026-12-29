#include "gadgetmenu.h"
#include "blot.h"
#include "clock.h"
#include "swfind.h"
struct SW;
extern "C" void ClearHandsOff(SW *psw, int grf);
extern "C" void GadgetMenu_RefreshFlags(GADGETMENU *);
extern "C" void GadgetMenu_SelectGadget(GADGETMENU *, int);
struct MENU;
extern "C" void Menu_SetDialog(MENU *self, int kind, int arg);
extern "C" void SetClockRate(CLOCK *clocks, int index, float rate);
struct SW;
extern "C" void SetHandsOff(SW *psw, int grf);
extern SW g_sw;
extern GADGETMENUENTRY g_agadgetmenuSly[];
extern GADGETMENUENTRY g_agadgetmenuBentley[];
extern GADGETMENUENTRY g_agadgetmenuMurray[];
extern const float g_2a79cc;
extern "C" void GadgetMenu_SetPage(GADGETMENU *self, int page) {
    if (page == self->page) {
        return;
    }
    if (self->page == -1) {
        SetClockRate(&g_2dded0, 0, 0.0f);
        SetHandsOff(&g_sw, 0);
        self->Slot10();
    }
    GadgetMenu_SelectGadget(self, -1);
    self->page = page;
    self->tPage = g_2dded0.tReal;
    switch (page) {
    case -1: {
        BLOT *blot = self->pblot;
        if (blot != 0) {
            blot->Hide();
        }
        for (int ientry = 0; ientry < self->cgme; ientry++) {
            self->agme[ientry].labelCur = -1;
        }
        self->cgme = 0;
        self->agme = 0;
        SetClockRate(&g_2dded0, 0, 1.0f);
        ClearHandsOff(&g_sw, 0);
        self->Slot11();
        Menu_SetDialog(self, MENUDIALOG_None, -1);
        self->pblot = 0;
        self->oid = -1;
        break;
    }
    case 0:
        self->oid = 0x375;
        self->cgme = 0x12;
        self->agme = g_agadgetmenuSly;
        break;
    case 1:
        self->oid = 0x376;
        self->cgme = 9;
        self->agme = g_agadgetmenuBentley;
        break;
    case 2:
        self->oid = 0x377;
        self->cgme = 8;
        self->agme = g_agadgetmenuMurray;
        break;
    }
    if (self->page != -1) {
        GadgetMenu_RefreshFlags(self);
        BLOT *blot = (BLOT *)PloFindSwObject_thunk(&g_sw, 5, self->oid, 0);
        self->pblot = blot;
        if (blot == 0) {
            GadgetMenu_SetPage(self, -1);
            return;
        }
        blot->Select(0x318);
        float best = g_2a79cc;
        int bestId = -1;
        for (int ientry = 0; ientry < self->cgme; ientry++) {
            GADGETMENUENTRY *pgme = &self->agme[ientry];
            if (pgme->flags & GADGETMENUFLAG_Acquired) {
                float sum = pgme->x + pgme->y;
                if (sum < best) {
                    bestId = pgme->id;
                    best = sum;
                }
            }
        }
        GadgetMenu_SelectGadget(self, bestId);
    }
}
