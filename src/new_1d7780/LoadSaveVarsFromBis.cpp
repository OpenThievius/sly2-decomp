#include "sly2.h"
#include "gamesave.h"
#include "savevars.h"
struct Bis;
#include "alloc.h"
extern char g_2dd590[];
extern "C" {
unsigned ReadBufferedU16(Bis *);
void InitSymtab(SYMTAB *, int);
void ReadBufferedString(Bis *, char **, char *, int);
void AddSymtabEntry(SYMTAB *, char *, int);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void ReadBufferedStreamBytes(Bis *, int, void *);
void ValidateSaveData(SAVEVARS *, SAVEDATA *);
}

void LoadSaveVarsFromBis(SAVEVARS *vars, Bis *bis)
{
    int count = ReadBufferedU16(bis);
    InitSymtab(&vars->symtab, count);
    for (int index = 0; index < count; index++) {
        int symid = ReadBufferedU16(bis);
        char *name;
        ReadBufferedString(bis, &name, g_2dd590, 0x2D);
        AddSymtabEntry(&vars->symtab, name, symid);
    }
    int records = ReadBufferedU16(bis);
    vars->crec = records;
    ALLOCREQ req;
    req.cb = records * sizeof(SAVEVARREC);
    req.cbAlign = 0x10;
    vars->arec = (SAVEVARREC *)PvAllocSwImpl__Fi(&req);
    ReadBufferedStreamBytes(bis, records * sizeof(SAVEVARREC), vars->arec);
    ValidateSaveData(vars, &B_003D4A60);
}
