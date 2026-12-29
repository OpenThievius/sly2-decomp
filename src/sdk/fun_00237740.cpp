// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct ReadPacket {
    int firstLength;
    int secondLength;
    u8 *firstDestination;
    u8 *secondDestination;
    u8 firstData[0x40];
    u8 secondData[0x40];
};
struct PackedWord {
    u8 bytes[4];
};
struct PackedStatus {
    u8 bytes[0x40];
};
struct PackedEntry {
    u8 bytes[0x144];
};
void *memcpy(void *destination, const void *source, unsigned int length);
int iSignalSema(int semaphore);
extern u8 B_0044B300[][0x440];
extern int D_002C4A78;
extern int D_002C4A80;
extern volatile int g_aidSemaSifFs[32]; // volatile-ok: semaphore table shared with this interrupt callback (0x237740)

void func_00237740(int *packet) {
    int semaphore;
    int command;
    int *result;
    unsigned int resultLength;
    void *destination;
    unsigned int length;
    u8 *record;
    u8 *cached;
    u8 *uncached;
    int i;
    D_002C4A78 = D_002C4A80 ? packet[3] : 0;
    record = (u8 *)((u32)B_0044B300[D_002C4A78] | 0x20000000);
    *(PackedWord *)&semaphore = *(PackedWord *)(record);
    *(PackedWord *)&command = *(PackedWord *)(record + 4);
    *(PackedWord *)&result = *(PackedWord *)(record + 8);
    *(PackedWord *)&resultLength = *(PackedWord *)(record + 12);
    if (semaphore >= 0) {
        memcpy(result, record + 0x10, resultLength);
    }
    switch (command) {
    case 2: {
        ReadPacket *read = (ReadPacket *)(record + 0x14);
        if (read->firstLength > 0) {
            cached = read->firstDestination;
            uncached = (u8 *)((u32)cached | 0x20000000);
            for (i = 0; i < read->firstLength; i++) {
                cached[i] = uncached[i] = read->firstData[i];
            }
        }
        if (read->secondLength > 0) {
            cached = read->secondDestination;
            uncached = (u8 *)((u32)cached | 0x20000000);
            for (i = 0; i < read->secondLength; i++) {
                cached[i] = uncached[i] = read->secondData[i];
            }
        }
        break;
    }
    case 11:
        if (*result > 0) {
            *(PackedWord *)&destination = *(PackedWord *)(record + 0x14);
            *(PackedEntry *)destination = *(PackedEntry *)(record + 0x18);
        }
        break;
    case 12:
        *(PackedWord *)&destination = *(PackedWord *)(record + 0x14);
        *(PackedStatus *)destination = *(PackedStatus *)(record + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        *(PackedWord *)&destination = *(PackedWord *)(record + 0x14);
        *(PackedWord *)&length = *(PackedWord *)(record + 0x18);
        if (length > 0x400) {
            length = 0x400;
        }
        memcpy(destination, record + 0x1C, length);
        break;
    }
    if (semaphore < 0) {
        semaphore = -semaphore;
        for (i = 0; i < 32; i++) {
            if (g_aidSemaSifFs[i] == semaphore) {
                g_aidSemaSifFs[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(semaphore);
    }
}
}
