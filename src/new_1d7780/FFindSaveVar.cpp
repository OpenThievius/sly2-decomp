#include "savevars.h"

int FFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, SAVEVARLOC *psavevarloc)
{
    SAVEVARREC *base = psavevars->arec;
    if (base->irecChild == 0)
        return 0;
    int isym = 0;
    SAVEVARREC *prec = base + base->irecChild;
    psavevarloc->iElement = 0;
    for (;;) {
        if (prec->symid == ppath->asymid[isym]) {
            isym++;
            if (isym == ppath->csym) {
                psavevarloc->prec = prec;
                return 1;
            }
            if (prec->cElement != 0) {
                psavevarloc->prec = prec;
                psavevarloc->iElement = ppath->asymid[isym++];
                return isym == ppath->csym;
            }
            if (prec->savek != -1)
                return 0;
            if (prec->irecChild == 0)
                return 0;
            prec = psavevars->arec + prec->irecChild;
        } else {
            if (prec->irecNext == 0)
                return 0;
            prec = psavevars->arec + prec->irecNext;
        }
    }
}
