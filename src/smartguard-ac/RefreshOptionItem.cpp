#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "pausemenu.h"
#include "rumble.h"
/* the world's save paths psavepathMixerMode, psavepathNoVibration, psavepathReverseLookAround and psavepathReverseAim (sw.h) */
extern "C" SAVEPATH *g_sw_psavepathMixerMode, *g_sw_psavepathNoVibration, *g_sw_psavepathReverseLookAround, *g_sw_psavepathReverseAim;
extern "C" int B_003DD050; /* SNDSYSTEM::field_0x10, the headset setting */
extern "C" int g_2c2d8c;

static inline int ReadSave(SAVEPATH *path)
{
    return RefGetGameSaveValue(path, &g_savedata).m_tag.m_n;
}

/* rumble's setting (g_2c2d8c) */

/* Gives an option's item the kind that shows the current setting. */
extern "C" void RefreshOptionItem(PAUSEITEM *pitem)
{
    switch (pitem->kind) {
    case PAUSEKIND_ScreenPosition:
    case PAUSEKIND_EffectsVolume:
        break;
    case PAUSEKIND_MixerMode1:
    case PAUSEKIND_MixerMode2:
    case PAUSEKIND_MixerMode0: {
        int kind;
        switch (ReadSave(g_sw_psavepathMixerMode)) {
        case 0:
            kind = PAUSEKIND_MixerMode0;
            break;
        case 1:
            kind = PAUSEKIND_MixerMode1;
            break;
        case 2:
            kind = PAUSEKIND_MixerMode2;
            break;
        default:
            kind = PAUSEKIND_MixerMode0;
            break;
        }
        pitem->kind = kind;
        break;
    }
    case PAUSEKIND_HeadsetOn:
    case PAUSEKIND_HeadsetOff:
        pitem->kind = (B_003DD050 != 0) ? PAUSEKIND_HeadsetOn : PAUSEKIND_HeadsetOff;
        break;
    case PAUSEKIND_VibrationOn:
    case PAUSEKIND_VibrationOff: {
        int fOff;
        switch (g_2c2d8c) {
        case RUMBLE_FromSave:
            fOff = ReadSave(g_sw_psavepathNoVibration);
            break;
        case RUMBLE_On:
            fOff = 0;
            break;
        case RUMBLE_Off:
            fOff = 1;
            break;
        default:
            fOff = 0;
            break;
        }
        if (fOff != 0)
            pitem->kind = PAUSEKIND_VibrationOff;
        else
            pitem->kind = PAUSEKIND_VibrationOn;
        break;
    }
    case PAUSEKIND_LookAroundNormal:
    case PAUSEKIND_LookAroundReversed: {
        int fReversed = ReadSave(g_sw_psavepathReverseLookAround);
        if (fReversed != 0)
            pitem->kind = PAUSEKIND_LookAroundReversed;
        else
            pitem->kind = PAUSEKIND_LookAroundNormal;
        break;
    }
    case PAUSEKIND_AimNormal:
    case PAUSEKIND_AimReversed: {
        int fReversed = ReadSave(g_sw_psavepathReverseAim);
        if (fReversed != 0)
            pitem->kind = PAUSEKIND_AimReversed;
        else
            pitem->kind = PAUSEKIND_AimNormal;
        break;
    }
    }
}
