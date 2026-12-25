// SPDX-License-Identifier: GPL-3.0-or-later
/* Builds the TLB from the memory map's three tables (kernel, default, extended). */
#include "ps2inline.h"
typedef struct TlbEntry {
    int word0;
    int word1;
    int word2;
    int word3;
} TlbEntry;
typedef struct TlbMap {
    int kernelCount;
    int defaultCount;
    int extendedCount;
    int wiredCount;
    TlbEntry *kernelEntries;
    TlbEntry *defaultEntries;
    TlbEntry *extendedEntries;
} TlbMap;

extern TlbMap D_002C6098;
int func_002369E0(const char *format, ...);
void ExitProgram(int status) __asm__("exit");
void RFU086_WaitEvnetFlag(int index, int word0, int word1, int word2, int word3);
int func_0023B3A8(void)
{
    register int index asm("$25");  // steered: the index stays in $t9 across the calls, a register variable (source:sly1-decomp SetUpTlbEntries); honest best 42
    int end;
    TlbEntry *entry;

    func_002369E0("# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n", D_002C6098.kernelCount - 1, D_002C6098.kernelCount,
                  D_002C6098.kernelCount + D_002C6098.defaultCount - 1, D_002C6098.kernelCount + D_002C6098.defaultCount,
                  D_002C6098.kernelCount + D_002C6098.defaultCount + D_002C6098.extendedCount - 1);
    WriteWiredRegister(0);
    index = 0;
    end = D_002C6098.kernelCount;
    if (end > 0x30) {
        func_002369E0("# TLB over flow (1)");
        ExitProgram(1);
    }
    entry = D_002C6098.kernelEntries;
    for (; index < end; index++, entry++)
        RFU086_WaitEvnetFlag(index, entry->word0, entry->word1, entry->word2, entry->word3);
    end = index + D_002C6098.defaultCount;
    if (end > 0x30) {
        func_002369E0("# TLB over flow (2)");
        ExitProgram(1);
    }
    entry = D_002C6098.defaultEntries;
    for (; index < end; index++, entry++)
        RFU086_WaitEvnetFlag(index, entry->word0, entry->word1, entry->word2, entry->word3);
    D_002C6098.wiredCount = index;
    WriteWiredRegister(index);
    if (D_002C6098.extendedCount > 0) {
        end = index + D_002C6098.extendedCount;
        if (end > 0x30) {
            func_002369E0("# TLB over flow (3)");
            ExitProgram(1);
        }
        entry = D_002C6098.extendedEntries;
        for (; index < end; index++, entry++)
            RFU086_WaitEvnetFlag(index, entry->word0, entry->word1, entry->word2, entry->word3);
    }
    {
        int slot = index;
        index <<= 13;
        if (slot < 0x30) {
            u32 address = index + 0xE0000000;
            do {
                RFU086_WaitEvnetFlag(slot, 0, address, 0, 0);
                slot++;
                address += 0x2000;
            } while (slot < 0x30);
        }
    }
    return index;
}
