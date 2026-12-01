#include "clock.h"
#include "gadgetmenu.h"

struct FloatGlobal {
    f32 value;
};

extern "C" {

void GadgetMenu_InitPage(GADGETMENU *menu) {
    menu->page = -1;
    menu->clock = g_2dded0.tReal;
}
}
