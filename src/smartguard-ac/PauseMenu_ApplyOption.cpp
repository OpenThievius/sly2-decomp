#include "sly2.h"
#include "gamesave.h"
#include "screen.h"
#include "cref.h"
#include "sw.h"
/* the display offset that centers the picture */
#ifdef VERSION_EU
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#else
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#endif
extern "C" {
void PauseMenu_SetState(int, int);
void ApplyOptionsFromSave(SAVEDATA *);
extern SW B_003DD490;
extern float B_003DD18C, B_003DD190;
extern float RO_002F6468, RO_002F646C;
extern int g_2c2d8c;
}
extern "C" void PauseMenu_ApplyOption(int menu, int *option)
{
    switch (*option) {
    case 0x67:
        B_003D4A60.SetFloat(B_003DD490.psavepathMusicVolume, 1.0f - B_003DD190);
        PauseMenu_SetState(menu, 9);
        break;
    case 0x68:
        B_003D4A60.SetFloat(B_003DD490.psavepathEffectsVolume, 1.0f - B_003DD18C);
        PauseMenu_SetState(menu, 9);
        break;
    case 0x3F:
        B_003D4A60.SetFloat(B_003DD490.psavepathDxScreenCenter, RO_002F6468 - DISPLAY_X_CENTER);
        B_003D4A60.SetFloat(B_003DD490.psavepathDyScreenCenter, RO_002F646C - DISPLAY_Y_CENTER);
        PauseMenu_SetState(menu, 9);
        break;
    case 0x4E:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 0);
        break;
    case 0x4D:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 2);
        break;
    case 0x4C:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 1);
        break;
    case 0x4F:
    case 0x50:
        B_003D4A60.SetBool(B_003DD490.psavepathUseHeadset, *option == 0x4F);
        break;
    case 0x48:
    case 0x49:
    {
        int high = *option == 0x49;
        if (high) g_2c2d8c = 3;
        else g_2c2d8c = 2;
        B_003D4A60.SetBool(B_003DD490.psavepathNoVibration, high);
    }
        break;
    case 0x51:
    case 0x52:
        B_003D4A60.SetBool(B_003DD490.psavepathReverseLookAround, *option == 0x52);
        break;
    case 0x53:
    case 0x54:
        B_003D4A60.SetBool(B_003DD490.psavepathReverseAim, *option == 0x54);
        break;
    }
    ApplyOptionsFromSave(&B_003D4A60);
}
