#include "loot.h"
void func_0013C448(LOOT *self, int value)
{
    LOOTDEF *list = self->plootdefSel;
    unsigned count = list->cslot;
    if (count < 3) {
        list->aslot[count] = value;
        list->cslot = count + 1;
    }
}
