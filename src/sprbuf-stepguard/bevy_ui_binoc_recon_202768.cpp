#include "recon.h"

/* the field pblotB's subclass of BLOT keeps at 0xF4: the target it shows */
struct RECONBLOTVIEW {
    u8 unknown_0x0[0xF4];
    /* 0xF4 */ RECON *precon;
};

extern "C" {
void ClearHandsOff(void *, int);
void ClearReconVisibility(BINOCRECON *, int);
void HideReconLinks(BINOCRECON *);
int NewEmitter(int, int);
void SeekBlotLabel(BLOT *, int, float);
void SetBlotState(BLOT *, int);
void SetBlotModal(BLOT *, int);
void SetClockRate(void *, int, float);
void SetEmitterUnpositioned(int, int);
void SetHandsOff(void *, int);
void SetReconTargetDone(RECON *, int);
void SetWantedBlotState(BLOT *, int);
void ShowReconLinks(BINOCRECON *);
int StartStream(void *, int, int);
void StartWipe(void *, int, int);
void UpdateReconLinkFades(BINOCRECON *);
extern "C" void bevy_camera_follow_activity(void *, int, int);
void bevy_ui_binoc_recon_201f90(BINOCRECON *);
void bevy_ui_binoc_recon_202030(BINOCRECON *);
void bevy_ui_binoc_recon_2021f8(BINOCRECON *);
int bevy_ui_binoc_recon_2022d8(BINOCRECON *);
void func_0014FE28(void *);
void func_001FE5B8(void *, int, int);
void StopBlotSpriteLabel(BLOT *, int);
void PlayBlotSpriteLabel(BLOT *, int);
extern char B_002DE390;
extern char B_002DEB30;
extern char B_003DD040;
extern char B_003DD490;
extern char g_2dded0;
static inline int GrfOf(LO *plo)
{
    int grf = plo->grfSw;
    if (!(grf & 1))
        return *(int *)grf;
    return grf;
}
static inline void AddGrf(LO *plo, int bits)
{
    int grf = plo->grfSw;
    if (((grf ^ 1) & 1) != 0)
        *(int *)grf |= bits;
    else
        plo->grfSw = grf | bits;
}
void bevy_ui_binoc_recon_202768(BINOCRECON *binocRecon, int stateNew) {
    int old = binocRecon->state;
    if ((old != stateNew) && (binocRecon->pblotA != 0) && (binocRecon->pblotB != 0)) {
        int newIsRecon = (unsigned int)(stateNew - 8) < 2U;
        if (((unsigned int)(old - 8) < 2U) != newIsRecon) {
            if (newIsRecon != 0) {
                SetHandsOff(&B_003DD490, 0);
            } else {
                ClearHandsOff(&B_003DD490, 0);
            }
        }
        switch (binocRecon->state) {
        case -1:
        case 10:
            break;
        case 1:
            UpdateReconLinkFades(binocRecon);
            bevy_ui_binoc_recon_202030(binocRecon);
            PlayBlotSpriteLabel(binocRecon->pblotA, 0x35D);
            if (binocRecon->clist > 0) {
                PlayBlotSpriteLabel(binocRecon->pblotA, 0x35E);
            }
            bevy_ui_binoc_recon_2021f8(binocRecon);
            break;
        case 4:
            StopBlotSpriteLabel(binocRecon->pblotB, 0x359);
            break;
        case 5:
        case 6:
            StopBlotSpriteLabel(binocRecon->pblotB, 0x35A);
            break;
        case 7:
            StopBlotSpriteLabel(binocRecon->pblotA, 0x356);
            StopBlotSpriteLabel(binocRecon->pblotB, 0x356);
            StopBlotSpriteLabel(binocRecon->pblotB, 0x357);
            break;
        case 8: {
            LO *holder = *binocRecon->pplo;
            int tagged = holder->grfSw;
            int saved = binocRecon->grfSaved;
            if (!(tagged & 1)) {
                *(int *)tagged = saved | (*(int *)tagged & 1);
            } else {
                holder->grfSw = saved | (tagged & 1);
            }
            SetClockRate(&g_2dded0, 0, 1.0f);
            func_001FE5B8(&B_003DD040, 1, 1);
            StopBlotSpriteLabel(binocRecon->pblotA, 0x358);
            break;
        }
        case 9:
            func_0014FE28(&B_002DE390);
            SetBlotModal(binocRecon->pblotA, -1);
            binocRecon->pblotA->Select(0x310);
            if (binocRecon->pobjWipe != 0) {
                int stream = binocRecon->precon->stream;
                if (stream != -1) {
                    StartStream(&B_003DD040, stream, 0);
                }
                StartWipe(binocRecon->pobjWipe, 0x608, binocRecon->precon->stream);
            }
            SetReconTargetDone(binocRecon->precon, 1);
            bevy_camera_follow_activity(&B_002DEB30, 0xA, 0);
            binocRecon->precon = 0;
            if (bevy_ui_binoc_recon_2022d8(binocRecon) != 0) {
                PlayBlotSpriteLabel(binocRecon->pblotA, 0x35D);
                if (binocRecon->clist > 0) {
                    PlayBlotSpriteLabel(binocRecon->pblotA, 0x35E);
                }
            }
            bevy_ui_binoc_recon_2021f8(binocRecon);
            break;
        }
        int previous = binocRecon->state;
        binocRecon->state = stateNew;
        switch (stateNew) {
        case 0:
            binocRecon->sidA = -1;
            binocRecon->precon = 0;
            binocRecon->sidB = -1;
            ClearReconVisibility(binocRecon, previous);
            binocRecon->pblotA->Select(-1);
            HideReconLinks(binocRecon);
            bevy_ui_binoc_recon_201f90(binocRecon);
            bevy_camera_follow_activity(&B_002DEB30, 9, 0);
            return;
        case 1:
            StopBlotSpriteLabel(binocRecon->pblotA, 0x35D);
            binocRecon->pblotB->Select(0x339);
            return;
        case 5:
            PlayBlotSpriteLabel(binocRecon->pblotB, 0x35A);
            SeekBlotLabel(binocRecon->pblotB, 0x35A, 0.0f);
            return;
        case 6:
            PlayBlotSpriteLabel(binocRecon->pblotB, 0x35A);
            SeekBlotLabel(binocRecon->pblotB, 0x35A, 0.0f);
            return;
        case 7:
            SetEmitterUnpositioned(NewEmitter(0x52, previous), 0);
            binocRecon->sidA = binocRecon->precon->field_0xF4;
            PlayBlotSpriteLabel(binocRecon->pblotA, 0x356);
            PlayBlotSpriteLabel(binocRecon->pblotB, 0x356);
            PlayBlotSpriteLabel(binocRecon->pblotB, 0x357);
            return;
        case 8: {
            StopBlotSpriteLabel(binocRecon->pblotA, 0x35B);
            PlayBlotSpriteLabel(binocRecon->pblotA, 0x358);
            LO **handle = binocRecon->pplo;
            binocRecon->grfSaved = GrfOf(*handle) & ~1;
            AddGrf(*handle, 0x102);
            func_001FE5B8(&B_003DD040, 1, 0);
            SetClockRate(&g_2dded0, 0, 0.0f);
            return;
        }
        case 9:
            binocRecon->pblotB->Select(0x339);
            binocRecon->pblotA->Select(0x35C);
            SetBlotModal(binocRecon->pblotA, 0);
            return;
        case 3:
        case 4:
            ((RECONBLOTVIEW *)binocRecon->pblotB)->precon = binocRecon->precon;
            binocRecon->pblotB->Select(0x337);
            PlayBlotSpriteLabel(binocRecon->pblotB, 0x359);
            SeekBlotLabel(binocRecon->pblotB, 0x359, 0.0f);
            return;
        case 2:
            binocRecon->pblotB->Select(0x339);
            return;
        case 10:
            binocRecon->sidA = -1;
            binocRecon->precon = 0;
            binocRecon->sidB = -1;
            binocRecon->pblotB->Hide();
            binocRecon->pblotA->Hide();
            ShowReconLinks(binocRecon);
            bevy_camera_follow_activity(&B_002DEB30, 0xB, 0);
            return;
        case -1:
            if (previous != 0xA) {
                bevy_camera_follow_activity(&B_002DEB30, 0xB, 0);
                BLOT *first = binocRecon->pblotA;
                if (first->blots != 0) {
                    SetBlotState(first, 1);
                    SetWantedBlotState(binocRecon->pblotA, 1);
                }
                BLOT *second = binocRecon->pblotB;
                if (second->blots != 0) {
                    SetBlotState(second, 1);
                    SetWantedBlotState(binocRecon->pblotB, 1);
                }
            }
            break;
        }
    }
}
}
