#include "savevars.h"

int FFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, SAVEVARLOC *psavevarloc)
{
    SAVEVARREC *arec = psavevars->arec;
    if (arec->irecChild == 0)
        return 0;
    int isym = 0;
    SAVEVARREC *prec = arec + arec->irecChild;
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
            if (prec->savek != SAVEK_Group)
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
