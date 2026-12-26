#include "sly2.h"
#include "hashtable.h"
extern "C" {
void HashTable_Resize(HASHTABLE *, int);
int HashSz(int);
int *HashTable_Insert(HASHTABLE *table, int *key, int *value)
{
    table->centry++;
    if (!table->cbucket) HashTable_Resize(table, 0x35);
    unsigned hash = HashSz(*key);
    unsigned bucket = hash % table->cbucket;
    HEAPALLOC *alloc = table->palloc;
    HASHENTRY *entry = (HASHENTRY *)alloc->Alloc(0x10, 3);
    memset(entry, 0, 0x10);
    entry->hash = hash;
    entry->key = *key;
    entry->value = *value;
    entry->next = table->buckets[bucket];
    table->buckets[bucket] = entry;
    return &entry->value;
}
}
