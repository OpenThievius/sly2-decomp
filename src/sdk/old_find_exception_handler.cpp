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

    if (table != 0) {
        entryIndex = 0;
        if (table[0].start != 0xFFFFFFFF) {
            do {
                if (pc >= table[entryIndex].start && pc < table[entryIndex].end) {
                    if (bestIndex == -1 ||
                        (table[bestIndex].end >= table[entryIndex].end &&
                         table[entryIndex].start >= table[bestIndex].start)) {
                        bestIndex = entryIndex;
                    }
                } else if (bestIndex >= 0 && pc < table[entryIndex].start) {
                    break;
                }
                entryIndex++;
            } while (table[entryIndex].start != 0xFFFFFFFF);
        }
        if (bestIndex != -1) {
            return table[bestIndex].handler;
        }
    }
    return 0;
}
}
