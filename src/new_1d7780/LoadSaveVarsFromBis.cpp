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
void AddSymtabEntry(SYMTAB *psymtab, const char *pchz, int symid);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void ReadBufferedStreamBytes(Bis *, int, void *);
void ValidateSaveData(SAVEVARS *, SAVEDATA *);
}

extern "C" void LoadSaveVarsFromBis(SAVEVARS *vars, Bis *bis)
{
    int csym = ReadBufferedU16(bis);
    InitSymtab(&vars->symtab, csym);
    for (int index = 0; index < csym; index++) {
        int symid = ReadBufferedU16(bis);
        char *name;
        ReadBufferedString(bis, &name, g_2dd590, 0x2D);
        AddSymtabEntry(&vars->symtab, name, symid);
    }
    int crec = ReadBufferedU16(bis);
    vars->crec = crec;
    ALLOCREQ req;
    req.cb = crec * sizeof(SAVEVARREC);
    req.cbAlign = 0x10;
    vars->arec = (SAVEVARREC *)PvAllocSwImpl__Fi(&req);
    ReadBufferedStreamBytes(bis, crec * sizeof(SAVEVARREC), vars->arec);
    ValidateSaveData(vars, &g_savedata);
}
