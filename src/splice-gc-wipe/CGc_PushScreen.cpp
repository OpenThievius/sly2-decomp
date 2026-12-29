#include "dl.h"

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void CGc_UpdateTop(DL *);
int FFindDlEntry(DL *, void *);
extern DL g_gc;

void CGc_PushScreen(void *screen) {
    if (FFindDlEntry(&g_gc, screen) != 0) {
        RemoveDlEntry(&g_gc, screen);
    }
    PrependDlEntry(&g_gc, screen);
    CGc_UpdateTop(&g_gc);
}
}
