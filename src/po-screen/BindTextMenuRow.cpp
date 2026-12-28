#include "sly2.h"
#include "pausemenu.h"
#include "sw.h"
extern "C" {
extern PAUSEMENU g_pausemenu;
extern SW g_sw;
char *PchzStringFromId(SW *, int);
char *strcpy(char *destination, const char *source);
void BindTextMenuRow(char *pchzDest, int irow)
{
    PAUSEPAGE *ppage = &g_pausemenu.apage[g_pausemenu.depth - 1];
    if (ppage->citem == 0) return;
    int iitemTop = ppage->iitemCur - 3;
    int iitem = irow + iitemTop;
    while (iitem < 0) iitem += ppage->citem;
    iitem = iitem % ppage->citem;
    strcpy(pchzDest, PchzStringFromId(&g_sw, ppage->aitem[iitem].kind));
}
}
