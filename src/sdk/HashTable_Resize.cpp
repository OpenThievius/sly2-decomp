/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "hashtable.h"
extern "C" void HashTable_Resize(HASHTABLE *table, int newCount)
{
    HASHENTRY *cur; HASHENTRY *chain; int index; cur = chain = 0;
    for (index = 0; index < table->cbucket; index++) {
        cur = table->buckets[index];
        if (cur) {
            while (cur->next) cur = cur->next;
            cur->next = chain;
            chain = table->buckets[index];
        }
    }
    table->cbucket = newCount;
    HEAPALLOC *alloc = table->palloc;
    void *fresh = alloc->Realloc(table->buckets, newCount << 2, 3);
    table->buckets = (HASHENTRY **)fresh;
    memset(fresh, 0, table->cbucket << 2);
    cur = chain;
    while (cur) {
        HASHENTRY *next = cur->next;
        unsigned slot = cur->hash % table->cbucket;
        cur->next = table->buckets[slot];
        table->buckets[slot] = cur;
        cur = next;
    }
}
