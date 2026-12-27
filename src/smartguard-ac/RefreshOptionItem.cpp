#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "pausemenu.h"
extern "C" CRef RefGetGameSaveValue(void *, SAVEDATA *);
/* the world's save paths psavepathMixerMode, psavepathNoVibration, psavepathReverseLookAround and psavepathReverseAim (sw.h) */
extern "C" void *B_003E0FC0, *B_003E0FD8, *B_003E0FDC, *B_003E0FE0;
extern "C" int B_003DD050; /* SNDSYSTEM::field_0x10, the headset setting */
extern "C" int g_2c2d8c;

static inline int ReadSave(void *path)
{
    return RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
}

/* rumble's setting (g_2c2d8c) */
#define RUMBLE_FromSave 1
#define RUMBLE_On 2
#define RUMBLE_Off 3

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
        switch (ReadSave(B_003E0FC0)) {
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
            fOff = ReadSave(B_003E0FD8);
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
        int fReversed = ReadSave(B_003E0FDC);
        if (fReversed != 0)
            pitem->kind = PAUSEKIND_LookAroundReversed;
        else
            pitem->kind = PAUSEKIND_LookAroundNormal;
        break;
    }
    case PAUSEKIND_AimNormal:
    case PAUSEKIND_AimReversed: {
        int fReversed = ReadSave(B_003E0FE0);
        if (fReversed != 0)
            pitem->kind = PAUSEKIND_AimReversed;
        else
            pitem->kind = PAUSEKIND_AimNormal;
        break;
    }
    }
}
