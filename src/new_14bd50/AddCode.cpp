#include "types.h"
struct Entry { int *pvalue; u8 unknown_0x4[0xC]; int flag; };
extern "C" {
int FFindSlEntry();
void AppendSlEntry(void *, Entry *);
extern int B_002E0CB4;
void AddCode(void *list, Entry *entry)
{
    if (FFindSlEntry() == 0) {
        AppendSlEntry(list, entry);
        if (*entry->pvalue == B_002E0CB4) entry->flag = 1; else entry->flag = 0;
    }
}
}
