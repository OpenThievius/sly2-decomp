// SPDX-License-Identifier: GPL-3.0-or-later
#include "gsenv.h"
extern "C" {
/* DISPENV of gsenv.h with each register as one 64-bit word: its unions would alias every load of the GsCrtState fields */
struct DisplayRegisters {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
};
GsCrtState *func_002405F0();
int checkModelVersion();
void _GetGsDxDyOffset(int, int *, int *, int *, int *);
void func_00236960(const char *, ...);

void sceGsSetDefDispEnv(DisplayRegisters *env, s16 psm, s16 width, s16 height, s16 dx, s16 dy) {
    int offsetX, offsetY, offsetWidth, offsetHeight;
    GsCrtState *state = func_002405F0();
    if (!(state->mode == 2 || state->mode == 3) && checkModelVersion()) {
        _GetGsDxDyOffset(state->mode, &offsetX, &offsetY, &offsetWidth, &offsetHeight);
    } else {
        offsetX = offsetY = offsetWidth = offsetHeight = 0;
    }
    env->pmode = 0x66;
    if (state->interlace != 0) {
        if (state->ffmode == 0) {
            env->smode2 = 1;
        } else {
            env->smode2 = 3;
        }
    } else {
        env->smode2 = 2;
    }
    env->dispfb = ((u64)(psm & 0xF) << 15) | ((u64)(((width + 0x3F) >> 6) & 0x3F) << 9);
    if (state->mode == 2) {
        if (state->interlace == 1) {
            int magnify = (width + 0x9FF) / width;
            env->display = ((unsigned long)(magnify - 1) << 23) | ((unsigned long)(state->ffmode != 0 ? height * 2 - 1 : height - 1) << 44) |
                                (((unsigned long)(dx * magnify) + 0x27C + offsetX) & 0xFFF) |
                                ((unsigned long)((dy + offsetY + 0x32) & 0xFFF) << 12) | ((unsigned long)(magnify * width - 1) << 32);
        } else {
            env->display = ((unsigned long)(((width + 0x9FF) / width) - 1) << 23) | ((unsigned long)(height - 1) << 44) |
                                (((unsigned long)(dx * ((width + 0x9FF) / width)) + 0x27C + offsetX) & 0xFFF) |
                                ((unsigned long)((dy + offsetY + 0x19) & 0xFFF) << 12) | ((unsigned long)(((width + 0x9FF) / width) * width - 1) << 32);
        }
    } else if (state->mode == 3) {
        if (state->interlace == 1) {
            int magnify = (width + 0x9FF) / width;
            env->display = ((unsigned long)(magnify - 1) << 23) | ((unsigned long)(state->ffmode != 0 ? height * 2 - 1 : height - 1) << 44) |
                                (((unsigned long)(dx * magnify) + 0x290 + offsetX) & 0xFFF) |
                                ((unsigned long)((dy + offsetY + 0x48) & 0xFFF) << 12) | ((unsigned long)(magnify * width - 1) << 32);
        } else {
            env->display = ((unsigned long)(((width + 0x9FF) / width) - 1) << 23) | ((unsigned long)(height - 1) << 44) |
                                (((unsigned long)(dx * ((width + 0x9FF) / width)) + 0x290 + offsetX) & 0xFFF) |
                                ((unsigned long)((dy + offsetY + 0x24) & 0xFFF) << 12) | ((unsigned long)(((width + 0x9FF) / width) * width - 1) << 32);
        }
    } else if (state->mode == 0x50) {
        env->display = ((unsigned long)1 << 23) | ((unsigned long)(height - 1) << 44) |
                    (((unsigned long)((0x2D0 - width) / 2 * 2) + 0xE8 + dx * 2 + offsetX) & 0xFFF) |
                    ((unsigned long)((dy + offsetY + 0x23) & 0xFFF) << 12) | ((unsigned long)(width * 2 - 1) << 32);
    } else {
        func_00236960("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", state->mode);
    }
    env->bgcolor = 0;
}
}
