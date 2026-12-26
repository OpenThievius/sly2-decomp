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
int func_0023F640(sptr);
void func_0023F688(sptr, Builder_23F710 *, unsigned int *, int *);
int *func_0023F3D8(Builder_23F710 *, int);
void *malloc(int);
void func_0023F710(EHREGION *region) {
    Builder_23F710 builder;
    EHFDE **cursor;
    EHFDE **list;
    EHFDE **list2;
    int total;
    list = region->entries;
    if (list != 0) {
        cursor = list;
        total = 0;
        while (*cursor != 0) {
            total += func_0023F640((sptr)*cursor);
            cursor++;
        }
    } else {
        total = func_0023F640((sptr)region->source);
    }
    region->count = total;
    builder.first = malloc(total * 4);
    builder.second = malloc(total * 4);
    builder.firstCount = 0;
    builder.secondCount = 0;
    builder.low = 0xFFFFFFFF;
    builder.high = 0;
    list2 = region->entries;
    if (list2 != 0) {
        cursor = list2;
        while (*cursor != 0) {
            func_0023F688((sptr)*cursor, &builder, &builder.low, &builder.high);
            cursor++;
        }
    } else {
        func_0023F688((sptr)region->source, &builder, &builder.low, &builder.high);
    }
    region->entries = (EHFDE **)func_0023F3D8(&builder, total);
    region->low = builder.low;
    region->high = builder.high;
}
}
