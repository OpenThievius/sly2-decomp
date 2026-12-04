// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
struct ExceptionEntry {
    unsigned int start;
    unsigned int end;
    unsigned int handler;
};

unsigned int old_find_exception_handler(unsigned int pc, struct ExceptionEntry *table) {
    int bestIndex = -1;
    int entryIndex;
    struct ExceptionEntry *entry;

    if (table != 0) {
        entryIndex = 0;
        if (table->start != 0xFFFFFFFF) {
            entry = table;
            do {
                if (pc >= entry->start && pc < entry->end) {
                    if (bestIndex == -1 ||
                        (table[bestIndex].end >= entry->end && entry->start >= table[bestIndex].start)) {
                        bestIndex = entryIndex;
                    }
                } else if (bestIndex != -1 && pc < entry->start) {
                    break;
                }
                entry++;
                entryIndex++;
            } while (entry->start != 0xFFFFFFFF);
        }
        if (bestIndex != -1) {
            return table[bestIndex].handler;
        }
    }
    return 0;
}
}
