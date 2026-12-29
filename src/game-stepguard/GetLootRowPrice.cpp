#include "shopmenu.h"
extern "C" {
int sprintf(char *buffer, const char *format, ...);
extern SHOPMENU g_shopmenu;
extern LOOTROW g_alootrow[];
extern const char RO_002A79A0[];

void GetLootRowPrice(char *out, int row) {
    unsigned int loot = g_shopmenu.arow[g_shopmenu.ifirst + row].id;
    int price = 0;
    if (loot < CLOOTROW) {
        price = g_alootrow[loot].price;
    }
    if (price != 0) {
        sprintf(out, RO_002A79A0, price);
        return;
    }
    *out = 0;
}
}
