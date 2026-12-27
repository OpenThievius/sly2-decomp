#include "sly2.h"
#include "gamesave.h"
#include "screen.h"
#include "cref.h"
#include "sw.h"
#include "pausemenu.h"
/* the display offset that centers the picture */
#ifdef VERSION_EU
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#else
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#endif
extern "C" {
void PauseMenu_SetState(PAUSEMENU *, int);
void ApplyOptionsFromSave(SAVEDATA *);
extern SW B_003DD490;
extern float B_003DD18C, B_003DD190;
extern float RO_002F6468, RO_002F646C;
extern int g_2c2d8c;
}
/* rumble's setting (g_2c2d8c) */
#define RUMBLE_On 2
#define RUMBLE_Off 3

/* Stores the option's value in the save, then applies the save's options. The sliders' values are already live: they are read back. */
extern "C" void PauseMenu_ApplyOption(PAUSEMENU *pmenu, PAUSEITEM *pitem)
{
    switch (pitem->kind) {
    case PAUSEKIND_MusicVolume:
        B_003D4A60.SetFloat(B_003DD490.psavepathMusicVolume, 1.0f - B_003DD190);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_EffectsVolume:
        B_003D4A60.SetFloat(B_003DD490.psavepathEffectsVolume, 1.0f - B_003DD18C);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_ScreenPosition:
        B_003D4A60.SetFloat(B_003DD490.psavepathDxScreenCenter, RO_002F6468 - DISPLAY_X_CENTER);
        B_003D4A60.SetFloat(B_003DD490.psavepathDyScreenCenter, RO_002F646C - DISPLAY_Y_CENTER);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_MixerMode0:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 0);
        break;
    case PAUSEKIND_MixerMode2:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 2);
        break;
    case PAUSEKIND_MixerMode1:
        B_003D4A60.SetInt(B_003DD490.psavepathMixerMode, 1);
        break;
    case PAUSEKIND_HeadsetOn:
    case PAUSEKIND_HeadsetOff:
        B_003D4A60.SetBool(B_003DD490.psavepathUseHeadset, pitem->kind == PAUSEKIND_HeadsetOn);
        break;
    case PAUSEKIND_VibrationOn:
    case PAUSEKIND_VibrationOff:
    {
        int fOff = pitem->kind == PAUSEKIND_VibrationOff;
        if (fOff) g_2c2d8c = RUMBLE_Off;
        else g_2c2d8c = RUMBLE_On;
        B_003D4A60.SetBool(B_003DD490.psavepathNoVibration, fOff);
    }
        break;
    case PAUSEKIND_LookAroundNormal:
    case PAUSEKIND_LookAroundReversed:
        B_003D4A60.SetBool(B_003DD490.psavepathReverseLookAround, pitem->kind == PAUSEKIND_LookAroundReversed);
        break;
    case PAUSEKIND_AimNormal:
    case PAUSEKIND_AimReversed:
        B_003D4A60.SetBool(B_003DD490.psavepathReverseAim, pitem->kind == PAUSEKIND_AimReversed);
        break;
    }
    ApplyOptionsFromSave(&B_003D4A60);
}
