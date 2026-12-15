/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "gsenv.h"
extern "C" {
GsCrtState *func_002405F0(void);
int checkModelVersion(void);
void _GetGsDxDyOffset(int, int *, int *, int *, int *);
void func_00236960(const char *, ...);
extern const char D_002AB330[];
void sceGsSetDefDispEnv(DISPENV *env, short psm, short width, short height, short dx, short dy) {
    int offset[4];
    GsCrtState *info = func_002405F0();
    if ((unsigned int)(info->mode - 2) >= 2 && checkModelVersion()) {
        _GetGsDxDyOffset(info->mode, &offset[0], &offset[1], &offset[2], &offset[3]);
    } else {
        offset[3] = 0;
        offset[2] = 0;
        offset[1] = 0;
        offset[0] = 0;
    }
    unsigned short modeValue = info->mode;
    unsigned short field0Value = info->interlace;
    env->pmodeValue = 0x66;
    if (info->interlace == 0) {
        env->smode2 = 2;
    } else if (info->ffmode == 0) {
        env->smode2 = 1;
    } else {
        env->smode2 = 3;
    }
    env->dispfbValue = ((s64)(psm & 0xF) << 15) | ((s64)(((width + 0x3F) >> 6) & 0x3F) << 9);
    if ((short)modeValue == 2) {
        if ((short)field0Value == 1) {
            int magnify = (width + 0x9FF) / width;
            int positionX = (offset[0] + 0x27C + dx * magnify) & 0xFFF;
            int positionY = (dy + offset[1] + 0x32) & 0xFFF;
            int rows = info->ffmode != 0 ? height * 2 - 1 : height - 1;
            env->displayValue = (((s64)(magnify - 1) << 23) | ((s64)(width * magnify - 1) << 32)) | (positionX | ((u64)rows << 44)) | ((u64)positionY << 12);
        } else {
            int magnify = (width + 0x9FF) / width;
            int positionX = (offset[0] + 0x27C + dx * magnify) & 0xFFF;
            int positionY = (dy + offset[1] + 0x19) & 0xFFF;
            env->displayValue = (((s64)(magnify - 1) << 23) | ((s64)(width * magnify - 1) << 32)) | (positionX | ((u64)(height - 1) << 44)) | ((u64)positionY << 12);
        }
    } else if ((short)modeValue == 3) {
        if ((short)field0Value == 1) {
            int magnify = (width + 0x9FF) / width;
            int positionX = (offset[0] + 0x290 + dx * magnify) & 0xFFF;
            int positionY = (dy + offset[1] + 0x48) & 0xFFF;
            int rows = info->ffmode != 0 ? height * 2 - 1 : height - 1;
            env->displayValue = (((s64)(magnify - 1) << 23) | ((s64)(width * magnify - 1) << 32)) | (positionX | ((u64)rows << 44)) | ((u64)positionY << 12);
        } else {
            int magnify = (width + 0x9FF) / width;
            int positionX = (offset[0] + 0x290 + dx * magnify) & 0xFFF;
            int positionY = (dy + offset[1] + 0x24) & 0xFFF;
            env->displayValue = (((s64)(magnify - 1) << 23) | ((s64)(width * magnify - 1) << 32)) | (positionX | ((u64)(height - 1) << 44)) | ((u64)positionY << 12);
        }
    } else if ((short)modeValue == 0x50) {
        int positionX = (offset[0] + (0x2D0 - width) / 2 * 2 + dx * 2 + 0xE8) & 0xFFF;
        int positionY = (offset[1] + dy + 0x23) & 0xFFF;
        env->displayValue = ((u64)(height - 1) << 44) | ((s64)(width * 2 - 1) << 32) | (positionX | 0x800000) | ((u64)positionY << 12);
    } else {
        func_00236960(D_002AB330, (short)modeValue);
    }
    env->bgcolor = 0;
}
}
