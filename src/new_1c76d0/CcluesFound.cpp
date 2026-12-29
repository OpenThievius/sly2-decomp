// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gamesave.h"
#include "sw.h"
#include "savevars.h"
#include "button_po_api.h"

void CopyAb(void *destination, void *source, unsigned int count);

extern "C" {
int IdCurrentLevel();
char *PvFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, char *pbBase);
int SymidFindSymtab(SYMTAB *symtab, const char *name);
extern SW g_sw;
extern const char RO_002A7788[];
}

/* Counts the clues found in the current level: the bits set in the saved words of its clue records. */
extern "C" int CcluesFound()
{
    int idLevel = IdCurrentLevel();
    if (idLevel == -1)
        return 0;
    u16 asym[5];
    SAVEPATH path;
    SAVEVARLOC level;
    int count = 0;
    SAVEPATH *plevel = PsavepathFromLevelRow(idLevel);
    CopyAb(asym, plevel->asymid, 6);
    path.csym = 3;
    path.asymid = asym;
    FFindSaveVar(&g_sw.savevars, &path, &level);
    path.csym = 5;
    asym[4] = SymidFindSymtab(&g_sw.savevars.symtab, RO_002A7788);
    unsigned irec = level.prec->irecChild;
    while (irec != 0) {
        SAVEVARREC *prec = &g_sw.savevars.arec[irec];
        asym[3] = prec->symid;
        unsigned bits = *(unsigned *)PvFindSaveVar(&g_sw.savevars, &path, (char *)&g_savedata);
        while (bits != 0) {
            bits &= bits - 1;
            count++;
        }
        irec = prec->irecNext;
    }
    return count;
}
