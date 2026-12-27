#include "sw.h"
#include "savevars.h"
extern SW B_003DD490;
extern "C" {
int IdCurrentLevel(void);
short SymidFindSymtab(void *, const char *);
SAVEPATH *func_002109B8(int);
SAVEPATH *PpathConcatStack(SAVEPATH *, SAVEPATH *);
extern const char RO_002A7790[];
}
static inline void *SymtabOfSave(char *save) { return save + 8; }

SAVEPATH *PpathVaultFlag()
{
    int idLevel = IdCurrentLevel();
    if (idLevel == -1)
        return 0;
    SAVEPATH path;
    u16 asym[2];
    asym[0] = SymidFindSymtab(SymtabOfSave(((char *)&B_003DD490.savevars)), RO_002A7790);
    path.csym = 1;
    path.asymid = asym;
    return PpathConcatStack(func_002109B8(idLevel), &path);
}
