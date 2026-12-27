// SPDX-License-Identifier: GPL-3.0-or-later
#include "drawentry.h"
/* one bucket per DRAWENTRY::kind */
#define BUCKET_COUNT 26
extern "C" {
void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
int func_00157A50(const void *, const void *);
int func_00157A98(const void *, const void *);
// Counting sort of the draw list into buckets by kind, then a depth sort of some of the buckets: func_00157A50 orders them far to
// near, func_00157A98 near to far. Returns the end of the last bucket.
int SortRenderRecords(int count, DRAWENTRY *records, DRAWENTRY **sorted, int *bucketStart, int *bucketEnd)
{
    int cursor[BUCKET_COUNT];
    int bucket;
    int index;
    for (bucket = BUCKET_COUNT - 1; bucket >= 0; bucket--)
        bucketEnd[bucket] = 0;
    for (index = 0; index < count; index++)
        bucketEnd[records[index].kind]++;
    bucketStart[0] = 0;
    cursor[0] = 0;
    for (bucket = 1; bucket < BUCKET_COUNT; bucket++) {
        bucketStart[bucket] = bucketEnd[bucket - 1];
        bucketEnd[bucket] += bucketStart[bucket];
        cursor[bucket] = bucketStart[bucket];
    }
    for (index = 0; index < count; index++)
        sorted[cursor[records[index].kind]++] = &records[index];
    qsort(sorted + bucketStart[5], bucketEnd[5] - bucketStart[5], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[6], bucketEnd[6] - bucketStart[6], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[10], bucketEnd[10] - bucketStart[10], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[1], bucketEnd[1] - bucketStart[1], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[2], bucketEnd[2] - bucketStart[2], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[25], bucketEnd[25] - bucketStart[25], sizeof(DRAWENTRY *), func_00157A50);
    qsort(sorted + bucketStart[21], bucketEnd[21] - bucketStart[21], sizeof(DRAWENTRY *), func_00157A98);
    return bucketEnd[BUCKET_COUNT - 1];
}
}
