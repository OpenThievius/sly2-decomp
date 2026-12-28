#include "types.h"

s32 FFindDlEntry(s32 *, void *);
extern s32 g_gc;

s32 CGc_FFindScreen(void *screen) {
    return FFindDlEntry(&g_gc, screen);
}
