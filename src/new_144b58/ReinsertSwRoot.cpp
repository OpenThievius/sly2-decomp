#include "sw.h"
extern "C" void RemoveSwRoot(SW *, DLE *);
struct DL;
extern "C" void InsertDlEntryBefore(DL *pdl, void *pvBefore, void *pv);
extern "C" void ReinsertSwRoot(SW *psw, DLE *proot)
{
    RemoveSwRoot(psw, proot);
    InsertDlEntryBefore(&psw->dlRoot, psw->field_0x39A4, proot);
}
