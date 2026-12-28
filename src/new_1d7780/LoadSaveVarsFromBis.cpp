#include "sly2.h"
#include "gamesave.h"
#include "savevars.h"
#include "alloc.h"
struct ALLOC;
extern ALLOC g_2dd590;
extern "C" {
struct BufferedStream;
u16 ReadBufferedU16(BufferedStream *stream);
void InitSymtab(SYMTAB *, int);
void ReadBufferedString(BufferedStream *stream, char **result, ALLOC *allocator, int argument);
void AddSymtabEntry(SYMTAB *psymtab, const char *pchz, int symid);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void ReadBufferedStreamBytes(BufferedStream *stream, int byteCount, void *destination);
void ValidateSaveData(SAVEVARS *, SAVEDATA *);
}

extern "C" void LoadSaveVarsFromBis(SAVEVARS *vars, BufferedStream *bis)
{
    int csym = ReadBufferedU16(bis);
    InitSymtab(&vars->symtab, csym);
    for (int index = 0; index < csym; index++) {
        int symid = ReadBufferedU16(bis);
        char *name;
        ReadBufferedString(bis, &name, &g_2dd590, 0x2D);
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
