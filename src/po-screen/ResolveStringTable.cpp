#include "sly2.h"
struct ARENA { int a, b, c, d; };
#include "stringtable.h"
#include "sw.h"
extern SW B_003DD490;
extern "C" int InitArena(ARENA *, int, char *);
extern "C" char *PchzStringFromId(SW *, int);
extern "C" char *PchzAllocCopyImpl(void *allocator, const char *source, s32 tag);
extern "C" unsigned strlen(const char *);

extern "C" void ResolveStringTable(STRINGTABLE *table)
{
    if (B_003DD490.field_0x4640 != 0) {
        ARENA arena;
        int ientry = 0;
        InitArena(&arena, table->bufferSize, table->buffer);
        for (; ientry < table->count; ientry++) {
            STRINGENTRY *entry = &table->entries[ientry];
            entry->pch = PchzStringFromId(&B_003DD490, entry->id);
            if (strlen(entry->pch) != 0)
                entry->pch = PchzAllocCopyImpl(&arena, entry->pch, 4);
            else
                entry->pch = 0;
        }
    }
}
