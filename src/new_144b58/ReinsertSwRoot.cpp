#include "sw.h"
extern "C" void RemoveSwRoot(SW *, DLE *);
extern "C" void InsertDlEntryBefore(DL *, void *, DLE *);
extern "C" void ReinsertSwRoot(SW *psw, DLE *proot)
{
    RemoveSwRoot(psw, proot);
    InsertDlEntryBefore(&psw->dlRoot, psw->field_0x39A4, proot);
}
