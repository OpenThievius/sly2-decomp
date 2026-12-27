#include "sw.h"
#include "savevars.h"
extern SW B_003DD490;
extern "C" {
int IdCurrentLevel(void);
int sprintf(char *, const char *, ...);
short SymidFindSymtab(void *, const char *);
SAVEPATH *func_002109B8(int);
SAVEPATH *PpathConcatStack(SAVEPATH *, SAVEPATH *);
extern const char RO_002A7768[];
extern const char RO_002A7788[];
}

static inline void *SymtabOfSave(char *save) { return save + 8; }

extern "C" SAVEPATH *PpathClueFlag(int idClue)
{
    int idLevel = IdCurrentLevel();
    if (idLevel == -1)
        return 0;
    SAVEPATH path;
    u16 asym[2];
    char buf[16];
    sprintf(buf, RO_002A7768, idClue);
    asym[0] = SymidFindSymtab(SymtabOfSave(((char *)&B_003DD490.savevars)), RO_002A7788);
    asym[1] = idClue;
    path.csym = 2;
    path.asymid = asym;
    return PpathConcatStack(func_002109B8(idLevel), &path);
}
