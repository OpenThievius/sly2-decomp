#include "sw.h"
#include "swcb.h"
#include "swheaps.h"
#include "basicvptr.h"
/* Sw_Construct sets SW's vtable pointer by hand, as a constructor would. */
SLOTHEAP *CreateSlotheapSwAlign(SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
extern "C" {
struct DL;
void InitDl__FP2DLi(DL *pdl, s32 ibDle);
void InitSl(void *, int);
int GetEffectSlotSize();
void *memset(void *, int, unsigned);
extern char D_002DC018[];
extern float D_002C3E60, D_002C3E64, D_002C3E68, D_002C3E6C;
SW *Sw_Construct(SW *this_)
{
    this_->pframe = 0;
    this_->psidebag = 0;
    ((BASICVPTR *)this_)->vtable = D_002DC018;
    CreateSlotheapSwAlign(&this_->slotheapRoot, ROOT_SIZE, 0x100, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapTimedcall, TIMEDCALL_SIZE, 0x100, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapCb, CB_SIZE, 0x100, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapSubscriber, SUBSCRIBER_SIZE, 0x200, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapOxa, OXA_SIZE, 0x300, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapOx, OX_SIZE, 0x400, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapMq, XP_SIZE, 0x100, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapAsega, ASEGA_SIZE, 0x100, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapAct, ACT_SLOT_SIZE, 0x400, 0x10);
    CreateSlotheapSwAlign(&this_->field_0x3DC4, PARTLINK_SIZE, 8, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapSma, SMA_SIZE, 0x80, 0x10);
    this_->field_0x3E00 = 0x80000000;
    CreateSlotheapSwAlign(&this_->field_0x3E44, 0x30, 0x40, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapHitfx, HITFX_SIZE, 0x40, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapRipg, RIPG_SIZE, 0x10, 0x10);
    int sizeEffect = GetEffectSlotSize();
    CreateSlotheapSwAlign(&this_->slotheapRip, (sizeEffect != 0) ? sizeEffect : RIP_SIZE, 0x80, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapBlipg, BLIPG_SIZE, 0x28, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapBlip, BLIP_SIZE, 0x80, 0x40);
    CreateSlotheapSwAlign(&this_->slotheapBlipSp, 0x560, 8, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapPcmd, 0x1C, 0x200, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapSeqnode, 0xF0, 0x20, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapXa, XA_SIZE, 0x10, 0x10);
    CreateSlotheapSwAlign(&this_->slotheapWkr, WKR_SIZE, 0x20, 0x10);
    CreateSlotheapSwAlign(&this_->field_0x413C, 0x30, 0x10, 0x10);
    CreateSlotheapSwAlign(&this_->field_0x4648, 0x40, 0x10, 0x10);
    CreateSlotheapSwAlign(&this_->field_0x4660, 0xD0, 0x10, 0x10);
    InitDl__FP2DLi(&this_->field_0x10, LO_DLE_SIBLING_OFFSET);
    InitDl__FP2DLi(&this_->dlRoot, ROOT_DLE_ROOT_OFFSET);
    InitDl__FP2DLi(&this_->dlRootNext, ROOT_DLE_ROOT_NEXT_OFFSET);
    InitDl__FP2DLi(&this_->dlOxa, OXA_DLE_OFFSET);
    InitDl__FP2DLi(&this_->dlOxaWorld, OXA_DLE_WORLD_OFFSET);
    InitDl__FP2DLi(&this_->dlOxaRecalc, OXA_DLE_RECALC_OFFSET);
    InitDl__FP2DLi(&this_->dlOxaDirty, OXA_DLE_DIRTY_OFFSET);
    InitDl__FP2DLi(&this_->dlAsega, ASEGA_NEXT_ALL_OFFSET);
    InitSl(&this_->ptimedcallFirst, TIMEDCALL_NEXT_OFFSET);
    InitSl(&this_->pcbFirst, CB_NEXT_OFFSET);
    InitDl__FP2DLi(&this_->dlTarget, 0xE0);
    InitDl__FP2DLi(&this_->dlCrv, 0x1B4);
    InitDl__FP2DLi(&this_->dlPipe, 0x1B4);
    InitDl__FP2DLi(&this_->dlXfmObject, 0x104);
    InitDl__FP2DLi(&this_->dlHbsk, HBSK_DLE_OFFSET);
    InitDl__FP2DLi(&this_->dlAttachCrv, 0x1B4);
    InitDl__FP2DLi(&this_->dlAttachCyl, 0x104);
    InitDl__FP2DLi(&this_->dlAttachFlat, 0x104);
    InitDl__FP2DLi(&this_->dlAttachPt, 0x104);
    InitDl__FP2DLi(&this_->dlCnvo, 0xE0);
    InitDl__FP2DLi(&this_->dlAttachZone, 0x154);
    InitDl__FP2DLi(&this_->dlSpire, 0x100);
    InitDl__FP2DLi(&this_->dlSma, SMA_NEXT_ALL_OFFSET);
    InitDl__FP2DLi(&this_->dlHitfx, HITFX_NEXT_OFFSET);
    InitDl__FP2DLi(&this_->dlStepguard, STEPGUARD_NEXT_OFFSET);
    InitDl__FP2DLi(&this_->field_0x3FC0, 0x174);
    InitSl(&this_->pvjoyFirst, JOY_NEXT_OFFSET);
    InitSl(&this_->slShdframes, SHDFRAMES_NEXT_OFFSET);
    InitSl(&this_->slSaa, SAA_NEXT_OFFSET);
    InitDl__FP2DLi(&this_->dlWkr, WKR_DLE_OFFSET);
    InitDl__FP2DLi(&this_->dlAlert, 0x20);
    InitDl__FP2DLi(&this_->dlHitfxsensor, 0x104);
    InitDl__FP2DLi(&this_->dlObstacleGroup, 0x1D0);
    InitDl__FP2DLi(&this_->dlObstacle, 0x1E0);
    InitDl__FP2DLi(&this_->dlTask, 0x88);
    InitDl__FP2DLi(&this_->field_0x3FE4, 0xE0);
    InitDl__FP2DLi(&this_->dlBsp, 0x130);
    InitDl__FP2DLi(&this_->dlBlotModal, 0xB4);
    InitSl(&this_->slStream, 0x4C);
    for (u32 i = 0; i < 0x200; i++)
        InitSl(&this_->aslOid[i], LO_NEXT_OID_OFFSET);
    f32 *pflFog = (f32 *)&this_->hsvFog;
    f32 *pgStepguardLm = this_->field_0x45E0;
    f32 *pgStepguardClq = this_->field_0x45D0;
    u32 *pgrfSlotFree = this_->grfLightSlotFree;
    SL *pslCid = this_->aslCid;
    for (s32 i = 0xC6; i >= 0; i--) {
        InitSl(pslCid, LO_NEXT_CID_OFFSET);
        pslCid++;
    }
    for (u32 i = 0; i < 0x200; i++)
        InitSl(&this_->field_0x1838[i], SCOPE_NEXT_OID_OFFSET);
    float scaleNear = D_002C3E6C, scaleFar = D_002C3E68, dNear = D_002C3E64, dFar = D_002C3E60;
    float dRange = dNear - dFar;
    ((f32 *)&this_->hsvFog)[0] = 180.0f;
    pflFog[1] = 255.0f;
    pflFog[2] = 255.0f;
    this_->scaleFog = 90.0f;
    this_->field_0x3E64 = 128.0f;
    this_->field_0x3E68 = 96.0f;
    this_->field_0x3E6C = 160.0f;
    this_->field_0x3C88 = 0x189;
    this_->field_0x3C80 = -1;
    this_->field_0x3C8C = -1;
    this_->fAaoxDirty = 1;
    this_->field_0x45E0[0] = scaleNear;
    this_->field_0x3F10 = -2;
    this_->alphaFog = 0;
    pgStepguardLm[1] = scaleFar;
    this_->field_0x45D0[0] = (dNear * scaleFar - dFar * scaleNear) / dRange;
    pgStepguardClq[1] = (scaleNear - scaleFar) / dRange;
    pgStepguardClq[2] = 0;
    this_->field_0x4740 = -1;
    this_->field_0x4750 = -60.0f;
    this_->tL3 = -60.0f;
    this_->fLightsDirty = 1;
    memset(pgrfSlotFree, -1, 0x20);
    return this_;
}
}
