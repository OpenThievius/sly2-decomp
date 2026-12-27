#include "sly2.h"
#include "pausemenu.h"
#include "sw.h"
extern "C" {
extern PAUSEMENU B_003D9ED0;
extern SW B_003DD490;
char *PchzStringFromId(SW *, int);
char *strcpy(char *destination, const char *source);
void BindTextMenuRow(char *pchzDest, int irow)
{
    PAUSEPAGE *ppage = &B_003D9ED0.apage[B_003D9ED0.depth - 1];
    if (ppage->citem == 0) return;
    int iitemTop = ppage->iitemCur - 3;
    int iitem = irow + iitemTop;
    while (iitem < 0) iitem += ppage->citem;
    iitem = iitem % ppage->citem;
    strcpy(pchzDest, PchzStringFromId(&B_003DD490, ppage->aitem[iitem].kind));
}
}
