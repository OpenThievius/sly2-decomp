#include "recon.h"
#include "recon_api.h"
#include "binoc.h"
#include "jt.h"
#include "blot.h"
struct WIPE;
struct SNDSYSTEM;
struct CLOCK;
struct SW;

/* pblotB as the blot that shows a target */
struct RECONBLOTVIEW {
    u8 unknown_0x0[0xF4];
    /* 0xF4 */ RECON *precon;
};

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct JOBMGR;
void ClearHandsOff(SW *psw, int grf);
void ClearReconVisibility(BINOCRECON *pbinocrecon);
AMB *NewEmitter(s32 sfxid);
void SeekBlotLabel(float fraction, BLOT *blot, int label);
void SetBlotState(BLOT *, int);
void SetClockRate(CLOCK *clocks, int index, float rate);
void SetHandsOff(SW *psw, int grf);
void SetReconTargetDone(RECON *, int);
void SetWantedBlotState(BLOT *, int);
void ShowReconLinks(BINOCRECON *);
void *StartStream(SNDSYSTEM *stream, int id, int noSubtitle);
void StartWipe(WIPE *wipe, int oid, int arg);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
void bevy_ui_binoc_recon_201f90(BINOCRECON *);
void ResetCplook(struct CPLOOK *look);
void func_001FE5B8(SNDSYSTEM *psnd, unsigned mask, int on);
void StopBlotSpriteLabel(BLOT *, int);
void PlayBlotSpriteLabel(BLOT *, int);
extern CPLOOK B_002DE390;
extern char g_jobmgr;
extern SNDSYSTEM g_sndsystem;
extern SW g_sw;
extern CLOCK g_2dded0;
/* the object's flags, wherever they are kept */
static inline int GrfOf(LO *plo)
{
    int grf = plo->grfSw;
    if (!(grf & 1))
        return *(int *)grf;
    return grf;
}
/* replaces the flags with bits, keeping the lowest bit of the word they are kept in */
static inline void SetGrf(LO *plo, int bits)
{
    int grf = plo->grfSw;
    if (!(grf & 1))
        *(int *)grf = bits | (*(int *)grf & 1);
    else
        plo->grfSw = bits | (grf & 1);
}
static inline void AddGrf(LO *plo, int bits)
{
    int grf = plo->grfSw;
    if (((grf ^ 1) & 1) != 0)
        *(int *)grf |= bits;
    else
        plo->grfSw = grf | bits;
}
void bevy_ui_binoc_recon_202768(BINOCRECON *pbinocrecon, int stateNew) {
    int stateOld = pbinocrecon->state;
    if ((stateOld != stateNew) && (pbinocrecon->pblotA != 0) && (pbinocrecon->pblotB != 0)) {
        int fHandsOff = stateNew == 8 || stateNew == 9;
        if ((stateOld == 8 || stateOld == 9) != fHandsOff) {
            if (fHandsOff != 0) {
                SetHandsOff(&g_sw, 0);
            } else {
                ClearHandsOff(&g_sw, 0);
            }
        }
        switch (pbinocrecon->state) {
        case -1:
        case 10:
            break;
        case 1:
            UpdateReconLinkFades(pbinocrecon);
            bevy_ui_binoc_recon_202030(pbinocrecon);
            PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x35D);
            if (pbinocrecon->clist > 0) {
                PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x35E);
            }
            bevy_ui_binoc_recon_2021f8(pbinocrecon);
            break;
        case 4:
            StopBlotSpriteLabel(pbinocrecon->pblotB, 0x359);
            break;
        case 5:
        case 6:
            StopBlotSpriteLabel(pbinocrecon->pblotB, 0x35A);
            break;
        case 7:
            StopBlotSpriteLabel(pbinocrecon->pblotA, 0x356);
            StopBlotSpriteLabel(pbinocrecon->pblotB, 0x356);
            StopBlotSpriteLabel(pbinocrecon->pblotB, 0x357);
            break;
        case 8: {
            SetGrf(pbinocrecon->pbinoc->pjt, pbinocrecon->grfSaved);
            SetClockRate(&g_2dded0, 0, 1.0f);
            func_001FE5B8(&g_sndsystem, 1, 1);
            StopBlotSpriteLabel(pbinocrecon->pblotA, 0x358);
            break;
        }
        case 9:
            ResetCplook(&B_002DE390);
            SetBlotModal(pbinocrecon->pblotA, BLOT_MODAL_NONE);
            pbinocrecon->pblotA->Select(0x310);
            if (pbinocrecon->pobjWipe != 0) {
                int stream = pbinocrecon->precon->stream;
                if (stream != -1) {
                    StartStream(&g_sndsystem, stream, 0);
                }
                StartWipe((WIPE *)pbinocrecon->pobjWipe, 0x608, pbinocrecon->precon->stream);
            }
            SetReconTargetDone(pbinocrecon->precon, 1);
            bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0xA, 0);
            pbinocrecon->precon = 0;
            if (bevy_ui_binoc_recon_2022d8(pbinocrecon) != 0) {
                PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x35D);
                if (pbinocrecon->clist > 0) {
                    PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x35E);
                }
            }
            bevy_ui_binoc_recon_2021f8(pbinocrecon);
            break;
        }
        int statePrev = pbinocrecon->state;
        pbinocrecon->state = stateNew;
        switch (stateNew) {
        case 0:
            pbinocrecon->sidA = -1;
            pbinocrecon->precon = 0;
            pbinocrecon->sidB = -1;
            ClearReconVisibility(pbinocrecon);
            pbinocrecon->pblotA->Select(-1);
            HideReconLinks(pbinocrecon);
            bevy_ui_binoc_recon_201f90(pbinocrecon);
            bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 9, 0);
            return;
        case 1:
            StopBlotSpriteLabel(pbinocrecon->pblotA, 0x35D);
            pbinocrecon->pblotB->Select(0x339);
            return;
        case 5:
            PlayBlotSpriteLabel(pbinocrecon->pblotB, 0x35A);
            SeekBlotLabel(0.0f, pbinocrecon->pblotB, 0x35A);
            return;
        case 6:
            PlayBlotSpriteLabel(pbinocrecon->pblotB, 0x35A);
            SeekBlotLabel(0.0f, pbinocrecon->pblotB, 0x35A);
            return;
        case 7:
            SetEmitterUnpositioned(NewEmitter(0x52), 0);
            pbinocrecon->sidA = pbinocrecon->precon->field_0xF4;
            PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x356);
            PlayBlotSpriteLabel(pbinocrecon->pblotB, 0x356);
            PlayBlotSpriteLabel(pbinocrecon->pblotB, 0x357);
            return;
        case 8: {
            StopBlotSpriteLabel(pbinocrecon->pblotA, 0x35B);
            PlayBlotSpriteLabel(pbinocrecon->pblotA, 0x358);
            BINOC *pbinoc = pbinocrecon->pbinoc;
            pbinocrecon->grfSaved = GrfOf(pbinoc->pjt) & ~1;
            AddGrf(pbinoc->pjt, 0x102);
            func_001FE5B8(&g_sndsystem, 1, 0);
            SetClockRate(&g_2dded0, 0, 0.0f);
            return;
        }
        case 9:
            pbinocrecon->pblotB->Select(0x339);
            pbinocrecon->pblotA->Select(0x35C);
            SetBlotModal(pbinocrecon->pblotA, BLOT_MODAL_LISTED);
            return;
        case 3:
        case 4:
            ((RECONBLOTVIEW *)pbinocrecon->pblotB)->precon = pbinocrecon->precon;
            pbinocrecon->pblotB->Select(0x337);
            PlayBlotSpriteLabel(pbinocrecon->pblotB, 0x359);
            SeekBlotLabel(0.0f, pbinocrecon->pblotB, 0x359);
            return;
        case 2:
            pbinocrecon->pblotB->Select(0x339);
            return;
        case 10:
            pbinocrecon->sidA = -1;
            pbinocrecon->precon = 0;
            pbinocrecon->sidB = -1;
            pbinocrecon->pblotB->Hide();
            pbinocrecon->pblotA->Hide();
            ShowReconLinks(pbinocrecon);
            bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0xB, 0);
            return;
        case -1:
            if (statePrev != 0xA) {
                bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0xB, 0);
                BLOT *pblotA = pbinocrecon->pblotA;
                if (pblotA->blots != BLOT_STATE_RELEASED) {
                    SetBlotState(pblotA, BLOT_STATE_HIDDEN);
                    SetWantedBlotState(pbinocrecon->pblotA, WANTED_BLOT_HIDDEN);
                }
                BLOT *pblotB = pbinocrecon->pblotB;
                if (pblotB->blots != BLOT_STATE_RELEASED) {
                    SetBlotState(pblotB, BLOT_STATE_HIDDEN);
                    SetWantedBlotState(pbinocrecon->pblotB, WANTED_BLOT_HIDDEN);
                }
            }
            break;
        }
    }
}
}
