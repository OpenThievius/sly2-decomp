/* SPDX-License-Identifier: GPL-3.0-or-later */
/* HASHTABLE, a chained hash table from a word to a word (HashTable_Insert, HashTable_Resize, HashTable_Clear); its memory comes from its
   own allocator. C++ only. */
#ifndef SLY2_HASHTABLE_H
#define SLY2_HASHTABLE_H
#include "heapalloc.h"

struct HASHENTRY {
    /* 0x0 */ unsigned hash;    /* HashSz of the key; modulo the bucket count it is the bucket */
    /* 0x4 */ int key;
    /* 0x8 */ int value;
    /* 0xC */ HASHENTRY *next;
};

struct HASHTABLE {
    /* 0x0 */ int cbucket;
    /* 0x4 */ HASHENTRY **buckets;
    /* 0x8 */ int centry;
    /* 0xC */ HEAPALLOC *palloc;
};
#endif
