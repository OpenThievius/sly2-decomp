#include "loot.h"
/* appends a slot to the selected definition while it has room */
extern "C" void func_0013C448(LOOT *ploot, int slot)
{
    LOOTDEF *plootdef = ploot->plootdefSel;
    unsigned cslot = plootdef->cslot;
    if (cslot < 3) {
        plootdef->aslot[cslot] = slot;
        plootdef->cslot = cslot + 1;
    }
}
