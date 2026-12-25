#include "sly2.h"
#include "gamesave.h"
struct Bis;
#include "alloc.h"
struct SAVEVARS { int crec; void *arec; char symtab[1]; };
extern char g_2dd590[];
extern "C" {
unsigned ReadBufferedU16(Bis *);
void InitSymtab(void *, int);
void ReadBufferedString(Bis *, char **, char *, int);
void AddSymtabEntry(void *, char *, int);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void ReadBufferedStreamBytes(Bis *, int, void *);
void ValidateSaveData(SAVEVARS *, SAVEDATA *);
}

void LoadSaveVarsFromBis(SAVEVARS *vars, Bis *bis)
{
    int count = ReadBufferedU16(bis);
    InitSymtab(vars->symtab, count);
    for (int index = 0; index < count; index++) {
        int symid = ReadBufferedU16(bis);
        char *name;
        ReadBufferedString(bis, &name, g_2dd590, 0x2D);
        AddSymtabEntry(vars->symtab, name, symid);
    }
    int records = ReadBufferedU16(bis);
    vars->crec = records;
    ALLOCREQ req;
    req.cb = records * 10;
    req.cbAlign = 0x10;
    vars->arec = PvAllocSwImpl__Fi(&req);
    ReadBufferedStreamBytes(bis, records * 10, vars->arec);
    ValidateSaveData(vars, &B_003D4A60);
}
