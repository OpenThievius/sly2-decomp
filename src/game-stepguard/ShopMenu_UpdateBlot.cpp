#include "sly2.h"
#include "shopmenu.h"
#include "blot.h"
#include "fbsprite.h"
extern "C" {
void SwitchBlotSpriteLabel(BLOT *blot, s32 label, s32 *currentLabel);
extern "C" int ShopMenu_IrowEnd(SHOPMENU *shop);
void StopBlotSpriteLabel(BLOT *, int);
void ResetBlotSpriteAtDepth(BLOT *, int, int);
void PlayBlotSpriteLabel(BLOT *, int);
void PlayBlotSpriteLabelAtDepth(BLOT *, int, int);
extern "C" void SetBlotLabelTransform(BLOT *blot, int label, AFFINE2D *source);
extern int B_003DA570;
extern GADGETDEF g_agadgetdef[];
extern int D_002C3588[];
extern float RO_002C35B0;
}
extern "C" void ShopMenu_UpdateBlot(SHOPMENU *menu)
{
    if (menu->pblot->blots != BLOT_STATE_VISIBLE) return;
    AFFINE2D xf;
    memset(&xf, 0, sizeof(xf));
    xf.d = 1.0f;
    xf.a = 1.0f;
    int irowEnd = ShopMenu_IrowEnd(menu);
    if (menu->ifirst > 0) {
        int label = menu->mode == SHOPPAGE_Gadgets ? 0x4DA : 0x4A1;
        if (B_003DA570) {
            SetBlotLabelTransform(menu->pblot, label, &xf);
            xf.f += RO_002C35B0;
        }
        SwitchBlotSpriteLabel(menu->pblot, label, &menu->labelUp);
    } else {
        SwitchBlotSpriteLabel(menu->pblot, -1, &menu->labelUp);
    }
    int irow = menu->ifirst;
    if (irow < irowEnd) {
        /* &menu->arow[irow] */
        SHOPROW *prow = (SHOPROW *)(irow * sizeof(SHOPROW) + (sptr)menu->arow);
        do {
            int oid = D_002C3588[irow - menu->ifirst];
            switch (menu->mode) {
            case SHOPPAGE_Gadgets:
                if (prow->id != -1) {
                    switch (g_agadgetdef[prow->id].type) {
                    case 7: prow->label = 0x456; break;
                    case 9: prow->label = 0x458; break;
                    case 8: prow->label = 0x457; break;
                    }
                    PlayBlotSpriteLabelAtDepth(menu->pblot, 0x455, oid);
                    PlayBlotSpriteLabelAtDepth(menu->pblot, prow->label, oid);
                } else {
                    ResetBlotSpriteAtDepth(menu->pblot, 0x455, oid);
                    ResetBlotSpriteAtDepth(menu->pblot, prow->label, oid);
                    prow->label = -1;
                }
                break;
            case SHOPPAGE_Loot:
                if (prow->id != -1)
                    PlayBlotSpriteLabelAtDepth(menu->pblot, 0x455, oid);
                else
                    ResetBlotSpriteAtDepth(menu->pblot, 0x455, oid);
                break;
            }
            irow++;
            prow++;
        } while (irow < irowEnd);
    }
    if (menu->isel >= 0) {
        PlayBlotSpriteLabel(menu->pblot, 0x437);
        memset(&xf, 0, sizeof(xf));
        xf.f = RO_002C35B0 * (float)(menu->isel - menu->ifirst);
        xf.d = 1.0f;
        xf.a = 1.0f;
        SetBlotLabelTransform(menu->pblot, 0x437, &xf);
    } else {
        StopBlotSpriteLabel(menu->pblot, 0x437);
    }
    if (irowEnd < menu->count) {
        int label = menu->mode == SHOPPAGE_Gadgets ? 0x4DD : 0x4A4;
        if (B_003DA570) {
            SetBlotLabelTransform(menu->pblot, label, &xf);
            xf.f += RO_002C35B0;
        }
        SwitchBlotSpriteLabel(menu->pblot, label, &menu->labelDown);
    } else {
        SwitchBlotSpriteLabel(menu->pblot, -1, &menu->labelDown);
    }
    SwitchBlotSpriteLabel(menu->pblot, menu->dialogKind != MENUDIALOG_None ? 0x43B : 0x439, &menu->labelDialog);
}
