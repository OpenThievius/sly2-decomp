// SPDX-License-Identifier: GPL-3.0-or-later
// source:sly1-decomp HandlePauseMenuInput (src/main/pause_menu.cpp, AGPL-3.0, same maintainers): display register types, a draft
#include "types.h"
#include "pausemenu.h"
#include "lm.h"
#include "sndsystem.h"
/* the limits of the display offset the player can set */
#ifdef VERSION_EU
#define DISPLAY_X_MIN 438.0f
#define DISPLAY_X_MAX 874.0f
#define DISPLAY_Y_MIN 15.0f
#define DISPLAY_Y_MAX 129.0f
#else
#define DISPLAY_X_MIN 424.0f
#define DISPLAY_X_MAX 848.0f
#define DISPLAY_Y_MIN 10.0f
#define DISPLAY_Y_MAX 90.0f
#endif
/* views of a display environment's DISPLAY register (gsenv.h GsDisplay), as 64 bits and as its low word */
struct DisplayReg64 { u64 dx : 12; u64 dy : 11; u64 rest : 41; };
struct DisplayReg32 { u32 dx : 12; u32 dy : 11; u32 rest : 9; u32 hi; } __attribute__((aligned(8)));
struct DisplayRegs { u8 unknown_0x0[0x18]; DisplayReg32 display0; u8 unknown_0x20[0x20]; DisplayReg64 display1; };
extern "C" {
float GLimitLm__FP2LMf(LM *, float);
void SetSndbankVolumeFactor(SNDSYSTEM *, int, float, int);
void SeekBlotLabel(float fraction, BLOT *blot, int label);
struct JOY;
s32 UpdateJoyNavX(JOY *self);
struct JOY;
s32 UpdateJoyNavY(JOY *self);
u32 __fixunssfsi(float a);
extern DisplayRegs D_002DEB80;
extern SNDSYSTEM D_003DD040;
extern float RO_002F6468;
extern float RO_002F646C;
extern float D_002C01C8;
extern float D_002C01CC;
extern LM g_2bbb60;
extern float g_2ddf10;
}
static inline float ClampFloat(float value, float low, float high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}
/* One frame of changing an option with the stick: the two volumes (factor 1 of the sound banks), or the picture's position. */
extern "C" void PauseMenu_AdjustOption(PAUSEMENU *pmenu, PAUSEPAGE *ppage, PAUSEITEM *pitem)
{
    float volume;
    switch (pitem->kind) {
    case PAUSEKIND_MusicVolume: {
        float dx = (float)UpdateJoyNavX(pmenu->pjoy);
        if (dx != 0.0f) {
            volume = GLimitLm__FP2LMf(&g_2bbb60, D_003DD040.grid[1][1] + dx * g_2ddf10 * 1.5f);
            SetSndbankVolumeFactor(&D_003DD040, 1, volume, 1);
            SeekBlotLabel(volume, ppage->pblot, 0x315);
        }
        break;
    }
    case PAUSEKIND_EffectsVolume: {
        float dx = (float)UpdateJoyNavX(pmenu->pjoy);
        if (dx != 0.0f) {
            volume = GLimitLm__FP2LMf(&g_2bbb60, D_003DD040.grid[1][0] + dx * g_2ddf10 * 1.5f);
            SetSndbankVolumeFactor(&D_003DD040, 0, volume, 1);
            SetSndbankVolumeFactor(&D_003DD040, 3, volume, 1);
            SeekBlotLabel(volume, ppage->pblot, 0x315);
        }
        break;
    }
    case PAUSEKIND_ScreenPosition: {
        float dx = (float)UpdateJoyNavX(pmenu->pjoy);
        float dy = (float)UpdateJoyNavY(pmenu->pjoy);
        if (dx == 0.0f && dy == 0.0f)
            break;
        RO_002F6468 = ClampFloat(RO_002F6468 + dx * D_002C01C8, DISPLAY_X_MIN, DISPLAY_X_MAX);
        float y = ClampFloat(RO_002F646C + dy * D_002C01CC, DISPLAY_Y_MIN, DISPLAY_Y_MAX);
        RO_002F646C = y;
        DisplayRegs *regs = &D_002DEB80;
        s32 dxRegister = __fixunssfsi(RO_002F6468);
        DisplayReg64 display1 = regs->display1;
        DisplayReg32 display0 = regs->display0;
        display1.dx = dxRegister;
        display0.dx = dxRegister;
        regs->display1 = display1;
        regs->display0 = display0;
        s32 dyRegister = __fixunssfsi(y);
        display1.dy = dyRegister & ~1;
        display0.dy = dyRegister & 0x7FE;
        regs->display1 = display1;
        regs->display0 = display0;
        break;
    }
    }
}
