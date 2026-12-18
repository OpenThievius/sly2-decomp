// SPDX-License-Identifier: GPL-3.0-or-later
typedef struct ExceptionEntry {
    unsigned int first;
    unsigned int second;
    int value;
    unsigned int handlerArg;
} ExceptionEntry;

typedef struct ExceptionTable {
    int header00;
    int header04;
    ExceptionEntry entries[1];
} ExceptionTable;

typedef struct ExceptionHandler {
    int (*call)(struct ExceptionHandler *self, unsigned int arg, ExceptionTable *table);
} ExceptionHandler;

int find_exception_handler(unsigned int argument, ExceptionTable *table, ExceptionHandler *handler, int isEntry, int *pFound)
{
    int result;
    ExceptionEntry *base;
    ExceptionEntry *entry;
    int index;

    result = 0;
    *pFound = 1;
    if (table == 0)
        return result;
    index = 0;
    base = table->entries;
    if (isEntry != 0) {
        ExceptionEntry *cursor = (ExceptionEntry *)argument;
        index = cursor - base;
        argument = cursor->second - 1;
        if (base[index].first != 0xFFFFFFFF)
            index++;
    } else {
        argument = argument - 1;
    }
    for (entry = &base[index]; entry->first != 0xFFFFFFFF; entry++) {
        if (argument < entry->first)
            continue;
        if (argument >= entry->second)
            continue;
        if (entry->handlerArg == 0) {
            if (result == 0)
                result = entry->value;
            continue;
        }
        if (handler->call == 0 || handler->call(handler, entry->handlerArg, table) == 0)
            continue;
        if (result == 0)
            result = entry->value;
        *pFound = 0;
        return result;
    }
    return result;
}
