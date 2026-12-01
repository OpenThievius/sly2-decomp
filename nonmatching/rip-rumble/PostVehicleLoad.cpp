// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
union VU_SCALE { QW q; VECTOR v; };
struct WHEEL {
    int oid; char *pxf; char pad8[4]; float uSteer; float uSteerSide; char pad14[0x24 - 0x14]; u32 sTravelMin; u32 sTravelMax;
    char pad2c[4]; QW posRest; QW posTop; QW posBottom;
};
struct AXLE { int oid; char *pxf; int pact; char pad[0x14 - 0xC]; };
struct GUN { char pad0[0x18]; int oidSm; void *psm; void *psma; char pad24[0x2C - 0x24]; int oidXf; char *pxf; int pact; int oidMuzzle; void *pmuzzle; };
struct VEHICLE {
    char pad0[0x190]; int cwheel; char pad194[0x1A0 - 0x194]; WHEEL awheel[8]; float sWheelSpread; int caxle; AXLE aaxle[4];
    int cgun; GUN *apgun[28]; int oidCrv; char aslot[0x5AC - 0x570]; int pcrv;
};
void *memmove(void *, const void *, unsigned int);
extern "C" {
void PostSoLoad(VEHICLE *);
char *func_001F4C58(VEHICLE *, int, int);
QW ConvertAloPos(void *, VEHICLE *, QW);
int func_0012DC18(VEHICLE *, char *, int, int, int, QW);
void *PloFindSwObject_thunk(void *, int, int, VEHICLE *);
void *PsmaApplySm(void *, VEHICLE *, int, int);
int PcrvNew(int, int);
void func_001F1448(int, VEHICLE *, int, int, void *);
void func_001D14C0(VEHICLE *);
extern char B_003DD490[];
extern QW g_2a2dc0, g_2a2dd0;
}
static inline QW ScaleFromWord(u32 word)
{
    VU_SCALE scale;
    scale.q = VectorFromWord(word);
    return scale.q;
}
static inline float FloatMax(float first, float second) { return first > second ? first : second; }
void PostVehicleLoad(VEHICLE *pv)
{
    QW zero = VectorZero();
    QW posMax = zero;
    QW posMin = GeneralFromVector(zero);
    int iwheel;
    WHEEL *pwheel;
    PostSoLoad(pv);
    for (iwheel = 0; iwheel < pv->cwheel; iwheel++) {
        pwheel = &pv->awheel[iwheel];
        pwheel->pxf = func_001F4C58(pv, pwheel->oid, 0xD);
        if (pwheel->pxf == 0) {
            memmove(&pv->awheel[iwheel], &pv->awheel[iwheel + 1], (pv->cwheel - iwheel) * sizeof(WHEEL) - sizeof(WHEEL));
            iwheel--;
            pv->cwheel--;
        } else {
            QW pos = ConvertAloPos(0, pv, *(QW *)(pwheel->pxf + 0x70));
            pwheel->posRest = pos;
            VU_SCALE scale;
            QW maxScale = VectorFromWord(pwheel->sTravelMax);
            scale.q = maxScale;
            QW minScale = VectorFromWord(pwheel->sTravelMin);
            posMin = VectorMiniXyz(pos, posMin);
            posMax = VectorMaxXyz(pos, posMax);
            pwheel->posTop = ScaleAddX(pos, g_2a2dc0, maxScale);
            scale.q = minScale;
            pwheel->posBottom = ScaleAddX(pos, g_2a2dc0, minScale);
        }
    }
    char *pslot = pv->aslot;
    pv->sWheelSpread = LaneX(posMax) - LaneX(posMin);
    for (iwheel = 0; iwheel < pv->cwheel; iwheel++) {
        WHEEL *pwheel = &pv->awheel[iwheel];
        float spreadX = FloatMax(LaneX(posMax), -LaneX(posMin));
        float spreadY = FloatMax(LaneX(RotateWords3(posMax)), -LaneX(RotateWords3(posMin)));
        pwheel->uSteer = ((float *)&pwheel->posRest)[0] / spreadX;
        pwheel->uSteerSide = ((float *)&pwheel->posRest)[1] / spreadY;
    }
    int iaxle;
    for (iaxle = 0; iaxle < pv->caxle; iaxle++) {
        AXLE *paxle = &pv->aaxle[iaxle];
        paxle->pxf = func_001F4C58(pv, paxle->oid, 6);
        if (paxle->pxf == 0) {
            memmove(paxle, paxle + 1, (pv->caxle - iaxle) * sizeof(AXLE) - sizeof(AXLE));
            iaxle--;
            pv->caxle--;
        } else {
            paxle->pact = func_0012DC18(pv, paxle->pxf, 1, 7, 3, g_2a2dd0);
        }
    }
    int igun;
    for (igun = 0; igun < pv->cgun; igun++) {
        GUN **ppgun = &pv->apgun[igun];
        GUN *pgun = *ppgun;
        pgun->psm = PloFindSwObject_thunk(B_003DD490, 1, pgun->oidSm, pv);
        if (pgun->psm == 0) goto removeGun;
        pgun->pxf = func_001F4C58(pv, pgun->oidXf, 6);
        if (pgun->pxf == 0 && pgun->oidXf != -1) goto removeGun;
        pgun->pmuzzle = PloFindSwObject_thunk(B_003DD490, 1, pgun->oidMuzzle, pv);
        if (pgun->pmuzzle == 0 && pgun->oidMuzzle != -1) goto removeGun;
        pgun->psma = PsmaApplySm(pgun->psm, pv, -1, 0);
        if (pgun->pxf != 0)
            pgun->pact = func_0012DC18(pv, pgun->pxf, 1, 7, 3, g_2a2dd0);
        continue;
    removeGun:
        memmove(ppgun, &pv->apgun[igun + 1], (pv->cgun - igun) * sizeof(GUN *) - sizeof(GUN *));
        igun--;
        pv->cgun--;
    }
    pv->pcrv = PcrvNew(0x2C9, 0x10);
    func_001F1448(pv->oidCrv, pv, -1, 0, pslot);
    func_001D14C0(pv);
}
