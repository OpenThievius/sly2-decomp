// SPDX-License-Identifier: GPL-3.0-or-later
// Written from retail's disassembly; recognised as libgcc's frame-table lookup (GCC), no source opened or copied.
#include "types.h"
#include "ehframe.h"
extern "C" {
extern EHREGION *g_pglobalobjectFirst;
void frame_init(EHREGION *region);

/* the frame entry that covers address: the table whose range holds it, then a binary search of that table; 0 when there is none */
EHFDE *find_fde(unsigned address) {
    EHREGION *region;
    for (region = g_pglobalobjectFirst; region != 0; region = region->next) {
        if (region->low == 0) {
            frame_init(region);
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
