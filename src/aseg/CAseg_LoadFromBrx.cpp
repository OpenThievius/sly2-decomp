// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bis.h"
struct ACOBJ { virtual void LoadFromBrx(BufferedStream *pbis); };
struct ENTRY {
    unsigned id : 20;
    unsigned value : 10;
    unsigned flag : 1;
    unsigned kind : 1;
    ACOBJ *object;
};
struct RECORD { int field0; int field4; ACOBJ *object; };
struct EVENTS { int count; void *array; };
struct ASEG {
    char pad0[0x5C];
    int entryCount;
    ENTRY *entries;
    int recordCount;
    RECORD *records;
    char pad6c[8];
    float duration;
    char pad78[0x20];
    EVENTS eventsA;
    EVENTS eventsB;
    EVENTS eventsC;
};
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
ACOBJ *PacrNew(int);
ACOBJ *PacpNew__F4ACVK(int);
void LoadAsegEventsFromBrx(void *, BufferedStream *, int, int *, void *);
void LoadOptionsFromBrx__FPvP14BufferedStream(void *, BufferedStream *);
void CAseg_LoadFromBrx(ASEG *aseg, BufferedStream *pbis) {
    ALLOCREQ request;
    int index = 0;
    aseg->duration = pbis->ReadFloat();
    aseg->entryCount = pbis->ReadS16();
    request.cb = aseg->entryCount * 8;
    request.cbAlign = 0x10;
    aseg->entries = (ENTRY *)PvAllocSwImpl__Fi(&request);
    for (; index < aseg->entryCount; index++) {
        ENTRY *entry = &aseg->entries[index];
        entry->id = pbis->ReadS32();
        entry->value = pbis->ReadS16();
        int id = pbis->ReadS8();
        if (id != -1) {
            ACOBJ *object = PacrNew(id);
            entry->object = object;
            object->LoadFromBrx(pbis);
            entry->kind = 0;
        }
        id = pbis->ReadS8();
        if (id != -1) {
            ACOBJ *object = PacpNew__F4ACVK(id);
            entry->object = object;
            object->LoadFromBrx(pbis);
            entry->kind = 1;
        }
        entry->flag = pbis->ReadU8() != 0;
    }
    index = 0;
    int count = pbis->ReadU8();
    aseg->recordCount = count;
    request.cb = count * 0xC;
    request.cbAlign = 0x10;
    aseg->records = (RECORD *)AllocateZeroedFrontMemory(&request);
    for (; index < aseg->recordCount; index++) {
        RECORD *record = &aseg->records[index];
        record->field0 = pbis->ReadU8();
        record->field4 = pbis->ReadS32();
        ACOBJ *object = PacpNew__F4ACVK(pbis->ReadS8());
        record->object = object;
        object->LoadFromBrx(pbis);
    }
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->eventsA.count, &aseg->eventsA.array);
    LoadAsegEventsFromBrx(aseg, pbis, 1, &aseg->eventsB.count, &aseg->eventsB.array);
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->eventsC.count, &aseg->eventsC.array);
    LoadOptionsFromBrx__FPvP14BufferedStream(aseg, pbis);
}
}
