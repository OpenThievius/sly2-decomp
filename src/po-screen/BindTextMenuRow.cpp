#include "sly2.h"
#include "pausemenu.h"
extern "C" {
extern PAUSEMENU B_003D9ED0;
extern char B_003DD490[];
char *PchzStringFromId(void *, int);
char *strcpy(char *, const char *);
void BindTextMenuRow(char *pchzDest, int irow)
{
    PAUSEPAGE *pframe = &B_003D9ED0.apage[B_003D9ED0.depth - 1];
    if (pframe->citem == 0) return;
    int iitemBase = pframe->iitemCur - 3;
    int iitem = irow + iitemBase;
    while (iitem < 0) iitem += pframe->citem;
    iitem = iitem % pframe->citem;
    strcpy(pchzDest, PchzStringFromId(B_003DD490, pframe->aitem[iitem].kind));
}
}
