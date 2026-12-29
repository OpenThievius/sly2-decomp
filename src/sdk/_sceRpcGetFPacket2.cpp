// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
struct EntryTable {
    u8 unknown_0x0[0x1C];
    char *entries;
    int count;
};
extern "C" {
void *_sceRpcGetFPacket(void);
void *_sceRpcGetFPacket2(EntryTable *table, int index) {
    if (index < 0 || index >= table->count) {
        return _sceRpcGetFPacket();
    }
    return table->entries + index * 64;
}
}
