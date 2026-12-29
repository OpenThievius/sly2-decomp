// SPDX-License-Identifier: GPL-3.0-or-later
#include "cvector.h"
#include "heapalloc.h"

struct HashEntry;
struct HashTable { unsigned buckets; HashEntry **table; int count; HEAPALLOC *alloc; };

/* a vector's listener that keeps a hash table from each item's key to its index */
struct VECTORINDEX : VECTORLISTENER {
    /* 0xC */ CVECTOR *pvector;
    /* 0x10 */ int (*pfnKey)(int *pitem);
    /* 0x14 */ HashTable table;
};

extern "C" int *HashTable_Insert(HashTable *table, int *key, int *value);

/* the listener's slot 2 (VECTORLISTENER::OnAdd): Vector_NotifyAdd passes the address of the added item */
extern "C" void VectorIndex_OnAdd(VECTORINDEX *self, int *pitem)
{
    HashTable *table = &self->table;
    int index = pitem - self->pvector->ary.pb;
    int key = self->pfnKey(pitem);
    HashTable_Insert(table, &key, &index);
}
