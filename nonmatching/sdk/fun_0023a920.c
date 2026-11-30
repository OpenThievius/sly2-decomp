#include "types.h"
#include "ps2inline.h"
typedef struct CallbackEntry { void (*function)(s32, s32); s32 argument; u32 globalPointer; s32 pad; } CallbackEntry;
extern CallbackEntry B_0044E708[];
extern CallbackEntry *D_002C5A50;
extern s32 D_002C5A54;
u32 func_0023A920(s32 useDefaultTable, s32 context)
{
    CallbackEntry *table;
    CallbackEntry *entry;
    s32 tableCount;
    s32 count;
    u32 savedGlobalPointer;
    void (*callback)(s32, s32);
    if (useDefaultTable != 0) {
        table = B_0044E708;
        tableCount = 0x20;
    } else {
        table = D_002C5A50;
        tableCount = D_002C5A54;
    }
    savedGlobalPointer = ReadGlobalPointerClobber();
    if (tableCount > 0) {
        entry = table;
        count = tableCount;
        do {
            callback = entry->function;
            if (callback != 0) {
                SwapGlobalPointerFromRegisterClobber(entry->globalPointer);
                entry->function(context, entry->argument);
            }
            entry++;
        } while (--count != 0);
    }
    {
        u32 result = ReadGlobalPointerClobber();
        WriteGlobalPointerClobber(savedGlobalPointer);
        return result;
    }
}
