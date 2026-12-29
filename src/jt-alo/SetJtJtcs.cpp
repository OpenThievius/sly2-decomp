// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "lo.h"
#include "sly.h"
#include "asega.h"
#include "asegbl.h"
#include "clock.h"
#include "vu0inline.h"
#include "xf.h"
#include "sma.h"

struct PART : SO {
};
/* the part of the object of a jtcs state (SLY::ploJtcs) that SetJtJtcs reads */
struct JTCSINFO {
    u8 unknown_0x0[0x130];
    s32 sfx;
};
struct AMB;

extern "C" void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
struct CARRYPART;
extern "C" void Carry_SetState(CARRYPART *pcarry, int state);
extern "C" void ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(SLY *pjt, BL *pbl, ASEGBL *pasegbl);
extern "C" QW ConvertAloPos(LO *ploFrom, LO *ploTo, QW pos);
extern "C" AMB *NewEmitter(int sfx);
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void SeekSma(SMA *psma, int oid);
extern "C" void SetAmbPos(AMB *pamb, QW pos);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void SetAsegaArriveTime(ASEGA *pasega, float t);
extern "C" void HideSoGeom(SO *pso, GEOM *pgeom);
extern "C" void MarkSoOxaDirty(SO *pso);

extern "C" int B_002E1E44;
extern "C" int B_002E1E48;
extern "C" int g_ajtcsKeep[];
extern "C" float D_FLT_002BF430;
extern "C" float D_FLT_002BF434;
extern "C" float D_FLT_002BF438;
extern "C" float D_FLT_002BF43C;
extern "C" float D_FLT_002BF440;

// steer-ok: GMin keeps the operands of the min in order (matching.md "Register allocation"); same form as HitFx_GIntensity's GMin
#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: no <? on clang */
#endif

extern "C" void SetJtJtcs(SLY *psly, int jtcs)
{
    int jtcsOld = psly->jtcs;
    if (jtcsOld == jtcs)
        return;

    int fKeep = jtcs != -1 && jtcsOld != -1 && jtcs == g_ajtcsKeep[jtcsOld];
    if (!fKeep)
        HideSoGeom(psly, (GEOM *)psly->field_0x1A88);

    int sfxOld = -1;
    switch (psly->jtcs) {
    case -1:
        break;
    case 1:
        sfxOld = ((JTCSINFO *)psly->ploJtcs)->sfx;
        MarkSoOxaDirty(psly);
        break;
    case 2:
        MarkSoOxaDirty(psly);
        break;
    case 0:
        Carry_SetState((CARRYPART *)psly->carry, -1);
        break;
    }
    if (sfxOld != -1) {
        AMB *pamb = NewEmitter(sfxOld);
        SetEmitterUnpositioned(pamb, 0);
        SetAmbPos(pamb, PosLoWorld(psly));
    }

    float tLocal = 0.0f;
    ASEG *paseg = 0;
    float svt = 1.0f;
    float dtSeek = 0.0f;
    int sfxNew = -1;
    switch (jtcs) {
    case -1:
        psly->ptarget = 0;
        break;
    case 1:
        MarkSoOxaDirty(psly);
        break;
    case 2:
        MarkSoOxaDirty(psly);
        break;
    case 10:
        MarkSoOxaDirty(psly);
        paseg = psly->apasegHide[0];
        break;
    case 11:
        MarkSoOxaDirty(psly);
        paseg = psly->apasegHide[1];
        break;
    case 0:
        Carry_SetState((CARRYPART *)psly->carry, 0);
        svt = 0.0f;
        paseg = psly->pasegCarry;
        sfxNew = 0xF;
        tLocal = paseg->tLength * 0.5f;
        MarkSoOxaDirty(psly);
        psly->tJtcsNext = g_2dded0.t + 0.1f;
        break;
    case 3: {
        QW posHide = ConvertAloPos(0, psly, PosLoWorld(psly->apartHide[1]));
        QW posCane = ConvertAloPos(0, psly, psly->pxfCane->matWorld.row[3]);
        VECTOR posMid;
        VectorHolder scale = VectorHolderFromFloat(0.5f);
        *(QW *)&posMid = BlendX(scale.m_q, posHide, scale.m_q, posCane);
        if (psly->jts == 0) {
            if (B_002E1E44 != 0 || (B_002E1E48 == 0 && posMid.y < 0.0f)) {
                jtcs = 6;
                goto sweep6;
            }
            jtcs = 7;
            goto sweep7;
        }
        if (B_002E1E44 != 0 || (B_002E1E48 == 0 && posMid.y < 0.0f)) {
            jtcs = 4;
            goto sweep4;
        }
        jtcs = 5;
        goto sweep5;
    }
    case 4:
    sweep4:
        sfxNew = 0xB;
        ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(psly, &psly->asweep[0].bl, psly->asweep[0].pasegbl);
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF434;
        dtSeek = D_FLT_002BF430;
        paseg = psly->asweep[0].pasegbl;
        break;
    case 5:
    sweep5:
        sfxNew = 0xB;
        ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(psly, &psly->asweep[1].bl, psly->asweep[1].pasegbl);
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF438;
        dtSeek = D_FLT_002BF430;
        paseg = psly->asweep[1].pasegbl;
        break;
    case 6:
    sweep6:
        sfxNew = 0xB;
        ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(psly, &psly->asweep[2].bl, psly->asweep[2].pasegbl);
        dtSeek = D_FLT_002BF430;
        paseg = psly->asweep[2].pasegbl;
        if (IsmsFindSmOptional__FP2SM3OID(psly->psm, 0x17B) >= 0)
            SeekSma((SMA *)psly->field_0x1034, 0x17B);
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF434;
        break;
    case 7:
    sweep7:
        sfxNew = 0xB;
        ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(psly, &psly->asweep[3].bl, psly->asweep[3].pasegbl);
        dtSeek = D_FLT_002BF430;
        paseg = psly->asweep[3].pasegbl;
        if (IsmsFindSmOptional__FP2SM3OID(psly->psm, 0x17B) >= 0)
            SeekSma((SMA *)psly->field_0x1034, 0x17B);
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF438;
        break;
    case 8:
        paseg = psly->pasegJtcs8;
        break;
    case 9:
        paseg = psly->pasegJtcs9;
        break;
    case 12:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[0];
        psly->field_0x18EC = 1;
        if (psly->jts == 0 && IsmsFindSmOptional__FP2SM3OID(psly->psm, 0x17B) >= 0)
            SeekSma((SMA *)psly->field_0x1034, 0x17B);
        break;
    case 13:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[1];
        psly->field_0x18EC = 1;
        if (psly->jts == 0 && IsmsFindSmOptional__FP2SM3OID(psly->psm, 0x17B) >= 0)
            SeekSma((SMA *)psly->field_0x1034, 0x17B);
        break;
    case 14:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[2];
        psly->field_0x18EC = 1;
        break;
    case 15:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[3];
        psly->field_0x18EC = 1;
        break;
    case 16:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[4];
        psly->field_0x18EC = 1;
        break;
    case 17:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[5];
        psly->field_0x18EC = 1;
        break;
    case 18:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[6];
        psly->field_0x18EC = 1;
        break;
    case 19:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[7];
        psly->field_0x18EC = 1;
        break;
    case 20:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[8];
        psly->field_0x18EC = 1;
        break;
    case 21:
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        paseg = psly->apasegJtcs[9];
        psly->field_0x18EC = 1;
        break;
    case 22:
    case 23:
        if (jtcs == 22)
            paseg = psly->apasegJtcs[13];
        else
            paseg = psly->apasegJtcs[14];
        psly->tJtcsNext = g_2dded0.t + D_FLT_002BF440;
        dtSeek = D_FLT_002BF43C;
        psly->field_0x18EC = 0;
        if (psly->jts == 0 && IsmsFindSmOptional__FP2SM3OID(psly->psm, 0x17B) >= 0)
            SeekSma((SMA *)psly->field_0x1034, 0x17B);
        break;
    }

    if (fKeep) {
        ASEGA *pasega = psly->pasegaJtcs;
        sfxNew = -1;
        tLocal = GMin(pasega->tLocal, paseg->tLength);
        svt = pasega->svtLocal;
        svt /= pasega->svtMaster;
    } else {
        psly->field_0x18E4 = 0;
    }

    int fHideOld = psly->jtcs == 11 || psly->jtcs == 2;
    int fHideNew = jtcs == 11 || jtcs == 2;
    if (fHideOld != fHideNew) {
        if (jtcs == 11 || jtcs == 2) {
            psly->apartHide[2]->Add();
            psly->apartHide[2]->SetPosMatFromLo(psly->apartHide[0]);
            psly->apartHide[0]->Remove();
        } else {
            psly->apartHide[0]->Add();
            psly->apartHide[0]->SetPosMatFromLo(psly->apartHide[2]);
            psly->apartHide[2]->Remove();
        }
    }

    psly->jtcs = jtcs;
    psly->tJtcs = g_2dded0.t;
    psly->cbounds = 0;
    ApplyAsegToHandle(paseg, (ALO *)psly, tLocal, svt, 1, &psly->pasegaJtcs);
    if (dtSeek != 0.0f)
        SetAsegaArriveTime(psly->pasegaJtcs, g_2dded0.t + dtSeek);
    if (sfxNew != -1) {
        AMB *pamb = NewEmitter(sfxNew);
        SetEmitterUnpositioned(pamb, 0);
        SetAmbPos(pamb, PosLoWorld(psly));
    }
}
