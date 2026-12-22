/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ehframe.h"

typedef struct FrameEntryList {
    struct EHFDE **entries;
    u32 count;
} FrameEntryList;

static inline int CompareFrameEntries(const struct EHFDE *left, const struct EHFDE *right)
{
    return left->pcBegin - right->pcBegin;
}

/* Splits `sorted` in two: the entries that keep an ascending chain of addresses stay in it, the ones that break the chain move to `unsorted`. */
void func_00240050(FrameEntryList *sorted, FrameEntryList *unsorted)
{
    u32 count = sorted->count;
    u32 previous[count]; /* for each entry kept, the one before it in the chain */
    u32 last = 0xFFFFFFFF;
    u32 index;
    u32 other; /* the chain's entry compared with `index`, then the next free place of the kept entries */

    for (index = 0; index < count; index++) {
        for (other = last; other != 0xFFFFFFFF; other = previous[other]) {
            if (CompareFrameEntries(sorted->entries[index], sorted->entries[other]) >= 0)
                break;
            unsorted->entries[unsorted->count++] = sorted->entries[other];
            sorted->entries[other] = 0;
        }
        previous[index] = other;
        last = index;
    }
    for (index = 0, other = 0; index < count; index++) {
        if (sorted->entries[index] != 0)
            sorted->entries[other++] = sorted->entries[index];
    }
    sorted->count = other;
}
