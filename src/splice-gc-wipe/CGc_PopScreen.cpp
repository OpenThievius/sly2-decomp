#include "dl.h"

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void CGc_UpdateTop(DL *);
int FFindDlEntry(DL *, void *);
extern DL B_003D9E70;

void CGc_PopScreen(void *screen) {
    if (FFindDlEntry(&B_003D9E70, screen) != 0) {
        RemoveDlEntry(&B_003D9E70, screen);
        CGc_UpdateTop(&B_003D9E70);
    }
}
}
