#include "types.h"
#include "ehframe.h"
extern "C" {
struct Builder_23F710 {
    void *first;
    int firstCount;
    void *second;
    int secondCount;
    unsigned int low;
    int high;
};
int count_fdes(sptr);
void add_fdes(sptr, Builder_23F710 *, unsigned int *, int *);
int *end_fde_sort(Builder_23F710 *, int);
void *malloc(int);
void frame_init(EHREGION *region) {
    Builder_23F710 builder;
    EHFDE **cursor;
    int total;
    EHFDE **list = region->entries;
    if (list != 0) {
        cursor = list;
        total = 0;
        while (*cursor != 0) {
            total += count_fdes((sptr)*cursor);
            cursor++;
        }
    } else {
        total = count_fdes((sptr)region->source);
    }
    region->count = total;
    builder.first = malloc(total * 4);
    builder.second = malloc(total * 4);
    builder.firstCount = 0;
    builder.secondCount = 0;
    builder.low = 0xFFFFFFFF;
    builder.high = 0;
    EHFDE **list2 = region->entries;
    if (list2 != 0) {
        cursor = list2;
        while (*cursor != 0) {
            add_fdes((sptr)*cursor, &builder, &builder.low, &builder.high);
            cursor++;
        }
    } else {
        add_fdes((sptr)region->source, &builder, &builder.low, &builder.high);
    }
    region->entries = (EHFDE **)end_fde_sort(&builder, total);
    region->low = builder.low;
    region->high = builder.high;
}
}
