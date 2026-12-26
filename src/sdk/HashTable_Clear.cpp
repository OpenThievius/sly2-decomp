#include "sly2.h"
#include "hashtable.h"

extern "C" void HashTable_Clear(HASHTABLE *pht)
{
    for (int ibucket = 0; ibucket < pht->cbucket; ibucket++) {
        HASHENTRY *pentry = pht->buckets[ibucket];
        while (pentry != 0) {
            HASHENTRY *pentryNext = pentry->next;
            pht->palloc->Free(pentry);
            pentry = pentryNext;
        }
    }
    memset(pht->buckets, 0, pht->cbucket << 2);
    pht->centry = 0;
    pht->palloc->Free(pht->buckets);
    pht->cbucket = 0;
    pht->buckets = 0;
}
