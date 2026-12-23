// SPDX-License-Identifier: GPL-3.0-or-later
// Written from retail's disassembly; the worker recognised libgcc's frame-table lookup (GCC), no source opened or copied.
#include "types.h"
#include "ehframe.h"
extern "C" {
/* One registered exception-frame table: the address range it covers and its entries sorted by address. func_0023F710 fills it on first use. */
struct EHREGION {
    unsigned low;
    unsigned high;
    void *source;
    EHFDE **entries;
    unsigned count;
    EHREGION *next;
};
extern EHREGION *B_00450278;
void func_0023F710(EHREGION *region);

/* the frame entry that covers address: the table whose range holds it, then a binary search of that table; 0 when there is none */
EHFDE *func_0023F850(unsigned address) {
    EHREGION *region;
    for (region = B_00450278; region != 0; region = region->next) {
        if (region->low == 0) {
            func_0023F710(region);
        }
        if (address >= region->low && address < region->high) {
            break;
        }
    }
    EHFDE *result = 0;
    if (region == 0) {
        return result;
    }
    unsigned first = 0;
    unsigned last = region->count;
    while (first < last) {
        unsigned middle = (first + last) / 2;
        EHFDE *entry = region->entries[middle];
        if (address < entry->pcBegin) {
            last = middle;
        } else if (address >= entry->pcBegin + *(unsigned *)entry->unknown_0xC) {
            first = middle + 1;
        } else {
            return entry;
        }
    }
    return result;
}
}
