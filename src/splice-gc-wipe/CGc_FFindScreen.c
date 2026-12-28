#include "types.h"
struct DL;

s32 FFindDlEntry(struct DL *pdl, void *pv);
extern s32 g_gc;

s32 CGc_FFindScreen(void *screen) {
    return FFindDlEntry(&g_gc, screen);
}
