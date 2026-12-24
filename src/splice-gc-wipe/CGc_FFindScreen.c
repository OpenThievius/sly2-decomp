#include "types.h"

s32 FFindDlEntry(s32 *, s32);
extern s32 B_003D9E70;

s32 CGc_FFindScreen(s32 screen) {
    return FFindDlEntry(&B_003D9E70, screen);
}
