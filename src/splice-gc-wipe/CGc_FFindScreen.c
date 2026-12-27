#include "types.h"

s32 FFindDlEntry(s32 *, void *);
extern s32 B_003D9E70;

s32 CGc_FFindScreen(void *screen) {
    return FFindDlEntry(&B_003D9E70, screen);
}
