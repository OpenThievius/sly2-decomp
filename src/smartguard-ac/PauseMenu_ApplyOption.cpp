#include "sly2.h"
#include "gamesave.h"
#include "screen.h"
#include "cref.h"
#include "sw.h"
#include "pausemenu.h"
#include "rumble.h"
/* the display offset that centers the picture */
#ifdef VERSION_EU
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#else
#define DISPLAY_X_CENTER GS_DISPLAY_DX
#define DISPLAY_Y_CENTER GS_DISPLAY_DY
#endif
extern "C" {
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
void ApplyOptionsFromSave(SAVEDATA *);
extern SW g_sw;
extern float g_uEffectsVolumeOption, g_uMusicVolumeOption;
extern float g_xDisplayOption, g_yDisplayOption;
extern int g_2c2d8c;
}
/* rumble's setting (g_2c2d8c) */

/* Stores the option's value in the save, then applies the save's options. The sliders' values are already live: they are read back. */
extern "C" void PauseMenu_ApplyOption(PAUSEMENU *pmenu, PAUSEITEM *pitem)
{
    switch (pitem->kind) {
    case PAUSEKIND_MusicVolume:
        g_savedata.SetFloat(g_sw.psavepathMusicVolume, 1.0f - g_uMusicVolumeOption);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_EffectsVolume:
        g_savedata.SetFloat(g_sw.psavepathEffectsVolume, 1.0f - g_uEffectsVolumeOption);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_ScreenPosition:
        g_savedata.SetFloat(g_sw.psavepathDxScreenCenter, g_xDisplayOption - DISPLAY_X_CENTER);
        g_savedata.SetFloat(g_sw.psavepathDyScreenCenter, g_yDisplayOption - DISPLAY_Y_CENTER);
        PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
        break;
    case PAUSEKIND_MixerMode0:
        g_savedata.SetInt(g_sw.psavepathMixerMode, 0);
        break;
    case PAUSEKIND_MixerMode2:
        g_savedata.SetInt(g_sw.psavepathMixerMode, 2);
        break;
    case PAUSEKIND_MixerMode1:
        g_savedata.SetInt(g_sw.psavepathMixerMode, 1);
        break;
    case PAUSEKIND_HeadsetOn:
    case PAUSEKIND_HeadsetOff:
        g_savedata.SetBool(g_sw.psavepathUseHeadset, pitem->kind == PAUSEKIND_HeadsetOn);
        break;
    case PAUSEKIND_VibrationOn:
    case PAUSEKIND_VibrationOff:
    {
        int fOff = pitem->kind == PAUSEKIND_VibrationOff;
        if (fOff) g_2c2d8c = RUMBLE_Off;
        else g_2c2d8c = RUMBLE_On;
        g_savedata.SetBool(g_sw.psavepathNoVibration, fOff);
    }
        break;
    case PAUSEKIND_LookAroundNormal:
    case PAUSEKIND_LookAroundReversed:
        g_savedata.SetBool(g_sw.psavepathReverseLookAround, pitem->kind == PAUSEKIND_LookAroundReversed);
        break;
    case PAUSEKIND_AimNormal:
    case PAUSEKIND_AimReversed:
        g_savedata.SetBool(g_sw.psavepathReverseAim, pitem->kind == PAUSEKIND_AimReversed);
        break;
    }
    ApplyOptionsFromSave(&g_savedata);
}
