/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

/* One protected range of a function's exception table; the table ends with an entry whose start is 0xFFFFFFFF. */
typedef struct ExceptionRange {
    u32 start;
    u32 end;
    void *handler;
    void *matchInfo; /* the type a catch accepts; 0 for a cleanup */
} ExceptionRange;

typedef struct ExceptionTable {
    int language;
    int version;
    ExceptionRange ranges[1];
} ExceptionTable;

typedef struct ExceptionInfo {
    int (*matches)(struct ExceptionInfo *info, void *matchInfo, ExceptionTable *table);
} ExceptionInfo;

/* Finds the handler for an exception thrown at `address`: the innermost range that holds it and accepts the exception, or the first cleanup.
   When `rethrown` is set, `address` is itself a range of the table and the search goes on after it. */
void *find_exception_handler(u32 address, ExceptionTable *table, ExceptionInfo *info, int rethrown, int *isCleanup)
{
    void *found = 0;
    ExceptionRange *ranges;
    int index;

    *isCleanup = 1;
    if (table == 0)
        goto done;
    index = 0;
    ranges = table->ranges;
    if (rethrown) {
        index = (ExceptionRange *)address - ranges;
        address = ((ExceptionRange *)address)->end - 1;
        if (ranges[index].start != 0xFFFFFFFF)
            index++;
    } else {
        address--;
    }
    for (; ranges[index].start != 0xFFFFFFFF; index++) {
        if (address >= ranges[index].start && address < ranges[index].end) {
            if (ranges[index].matchInfo != 0) {
                if (info->matches != 0 && info->matches(info, ranges[index].matchInfo, table) != 0) {
                    if (found == 0)
                        found = ranges[index].handler;
                    *isCleanup = 0;
                    goto done;
                }
            } else if (found == 0) {
                found = ranges[index].handler;
            }
        }
    }
done:
    return found;
}
