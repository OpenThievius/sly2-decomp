#include "types.h"
struct DL;

struct DL;
int FFindDlEntry(struct DL *pdl, void *pv);
extern s32 g_gc;

s32 CGc_FFindScreen(void *screen) {
    return FFindDlEntry(&g_gc, screen);
}
