/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "cmdqueue.h"

void func_00173358(struct CMDQUEUE *queue, s32 value) {
    s32 index = queue->count;
    struct CMDENTRY *entry;
    if (index < 0x80) {
        queue->count = index + 1;
        entry = &queue->entries[index];
        entry->kind = 2;
        entry->value = value;
    }
}
