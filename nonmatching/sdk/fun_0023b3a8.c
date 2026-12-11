// SPDX-License-Identifier: GPL-3.0-or-later
/* Draft: builds the TLB from the memory map's three tables (kernel, default, extended).
   Needs a shared helper that ps2inline.h lacks (proposed): WriteWiredRegister(u32) = `mtc0 %0, $6` then `sync.p`, kept in program order.
   It is declared extern here so the draft carries no asm of its own; the link check will not resolve it. */
typedef unsigned int u32;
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
void exit(int status);
void RFU086_WaitEvnetFlag(int index, int word0, int word1, int word2, int word3);
void WriteWiredRegister(u32 value);

int func_0023B3A8(void)
{
    int index;
    int end;
    TlbEntry *entry;

    func_002369E0("# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n", D_002C6098.kernelCount - 1, D_002C6098.kernelCount,
                  D_002C6098.kernelCount + D_002C6098.defaultCount - 1, D_002C6098.kernelCount + D_002C6098.defaultCount,
                  D_002C6098.kernelCount + D_002C6098.defaultCount + D_002C6098.extendedCount - 1);
    end = D_002C6098.kernelCount;
    WriteWiredRegister(0);
    if (end > 0x30) {
        func_002369E0("# TLB over flow (1)");
        exit(1);
    }
    index = 0;
    entry = D_002C6098.kernelEntries;
    for (; index < end; index++, entry++)
        RFU086_WaitEvnetFlag(index, entry->word0, entry->word1, entry->word2, entry->word3);
    end = index + D_002C6098.defaultCount;
    if (end > 0x30) {
        func_002369E0("# TLB over flow (2)");
        exit(1);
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
            exit(1);
        }
        entry = D_002C6098.extendedEntries;
        for (; index < end; index++, entry++)
            RFU086_WaitEvnetFlag(index, entry->word0, entry->word1, entry->word2, entry->word3);
    }
    {
        int slot = index;
        u32 address = (u32)index * 0x2000 + 0xE0000000;
        for (; slot < 0x30; slot++, address += 0x2000)
            RFU086_WaitEvnetFlag(slot, 0, address, 0, 0);
    }
    return index;
}
