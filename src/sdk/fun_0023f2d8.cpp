// SPDX-License-Identifier: GPL-3.0-or-later
// Written from retail's disassembly; the worker recognised libgcc's frame-table merge (GCC), no source opened or copied (ruled 2026-12-23).
// Behaviour: merges the sorted `incoming` list into the sorted `list`, from the back, in the room the caller left after `list`'s items.
extern "C" {
struct SortItem {
    int field0;
    int field4;
    int key;
};
struct SortList {
    SortItem **items;
    unsigned count;
};

static inline int CompareKeys(SortItem *left, SortItem *right) {
    return left->key - right->key;
}

void func_0023F2D8(SortList *list, SortList *incoming) {
    unsigned remaining = incoming->count;
    unsigned kept;
    SortItem *item;

    if (remaining > 0) {
        kept = list->count;
        do {
            remaining--;
            item = incoming->items[remaining];
            while (kept > 0 && CompareKeys(list->items[kept - 1], item) > 0) {
                list->items[kept + remaining] = list->items[kept - 1];
                kept--;
            }
            list->items[kept + remaining] = item;
        } while (remaining > 0);
        list->count += incoming->count;
    }
}
}
