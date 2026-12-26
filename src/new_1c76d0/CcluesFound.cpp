// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gamesave.h"
#include "sw.h"
#include "savevars.h"

void CopyAb(void *destination, void *source, unsigned int count);

extern "C" {
int IdCurrentLevel();
SAVEPATH *func_002109B8(int idLevel);
int FFindSaveVar(SAVEVARS *save, SAVEPATH *path, SAVEVARLOC *psavevarloc);
unsigned *PvFindSaveVar(SAVEVARS *save, SAVEPATH *path, void *defaultValue);
int SymidFindSymtab(SYMTAB *symtab, const char *name);
extern SW B_003DD490;
extern const char RO_002A7788[];
}

// CopyAb is declared `void`: retail's CopyAb uses $v0 only as scratch and returns nothing, and a `void *` return made the call set a dead
// $v0 (score 4). The locals are real (an array, a SAVEPATH, what FFindSaveVar finds), no padding struct.
int CcluesFound()
{
    int idLevel = IdCurrentLevel();
    if (idLevel == -1)
        return 0;
    u16 asym[5];
    SAVEPATH path;
    SAVEVARLOC level;
    int count = 0;
    SAVEPATH *plevel = func_002109B8(idLevel);
    CopyAb(asym, plevel->asymid, 6);
    path.csym = 3;
    path.asymid = asym;
    FFindSaveVar(&B_003DD490.savevars, &path, &level);
    path.csym = 5;
    asym[4] = SymidFindSymtab(&B_003DD490.savevars.symtab, RO_002A7788);
    unsigned irec = level.prec->irecChild;
    while (irec != 0) {
        SAVEVARREC *prec = &B_003DD490.savevars.arec[irec];
        asym[3] = prec->symid;
        unsigned bits = *PvFindSaveVar(&B_003DD490.savevars, &path, &B_003D4A60);
        while (bits != 0) {
            bits &= bits - 1;
            count++;
        }
        irec = prec->irecNext;
    }
    return count;
}
