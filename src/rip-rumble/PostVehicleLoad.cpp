// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "sw.h"
#include "vehicle.h"
#include "vehiclegun.h"
#include "moveab.h"
struct ACT1;

struct SM;
struct SMA;
struct CRV;

extern "C" {
void PostSoLoad(SO *);
struct SO;
XF *PxfFindSo(SO *pso, int oid, int dof);
QW ConvertAloPos(LO *, LO *, QW);
ACT1 *CreateXfAct1(ALO *palo, XF *pxf, int priority, int xfk, int mode, QW posTarget);
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
SMA *PsmaApplySm(SM *psm, ALO *paloRoot, int oidInitial, int grfapl);
CRV *PcrvNew(int, int);
void ReplaceSma(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
void func_001D14C0(struct VEHICLE *vehicle);
extern SW g_sw;
extern QW g_2a2dc0, g_2a2dd0;
}

#ifdef __mips__
static inline float GMax(float first, float second) { return first >? second; }
#else
static inline float GMax(float first, float second) { return first > second ? first : second; } /* host: clang has no >? */
#endif

extern "C" void PostVehicleLoad(VEHICLE *pvehicle)
{
    QW posMax = VectorZero();
    QW posMin = GeneralFromVector(posMax);
    int iwheel;
    VEHICLEWHEEL *pwheel;
    PostSoLoad(pvehicle);
    for (iwheel = 0; iwheel < pvehicle->cwheel; iwheel++) {
        pwheel = &pvehicle->awheel[iwheel];
        pwheel->pxf = PxfFindSo(pvehicle, pwheel->oid, 0xD);
        if (pwheel->pxf == 0) {
            MoveAb(&pvehicle->awheel[iwheel], &pvehicle->awheel[iwheel + 1], (pvehicle->cwheel - iwheel - 1) * sizeof(VEHICLEWHEEL));
            iwheel--;
            pvehicle->cwheel--;
        } else {
            QW pos = ConvertAloPos(0, pvehicle, pwheel->pxf->matWorld.row[3]);
            *(QW *)&pwheel->posRest = pos;
            posMin = VectorMiniXyz(pos, posMin);
            posMax = VectorMaxXyz(pos, posMax);
            *(QW *)&pwheel->posTop = ScaleAddXScaleFirst(pos, g_2a2dc0, VectorHolderFromValue(pwheel->lmTravel.gMax).m_q);
            pwheel->pos = ScaleAddXScaleFirst(pos, g_2a2dc0, VectorHolderFromValue(pwheel->lmTravel.gMin).m_q);
        }
    }
    pvehicle->sWheelbase = LaneX(posMax) - LaneX(posMin);
    for (iwheel = 0; iwheel < pvehicle->cwheel; iwheel++) {
        pwheel = &pvehicle->awheel[iwheel];
        pwheel->uX = pwheel->posRest.x / GMax(-LaneX(posMin), LaneX(posMax));
        pwheel->uY = pwheel->posRest.y / GMax(-LaneYInGeneralRegister(posMin), LaneYInGeneralRegister(posMax));
    }
    for (int iaxle = 0; iaxle < pvehicle->caxle; iaxle++) {
        VEHICLEAXLE *paxle = &pvehicle->aaxle[iaxle];
        paxle->pxf = PxfFindSo(pvehicle, paxle->oid, 6);
        if (paxle->pxf == 0) {
            MoveAb(&pvehicle->aaxle[iaxle], &pvehicle->aaxle[iaxle + 1], (pvehicle->caxle - iaxle - 1) * sizeof(VEHICLEAXLE));
            iaxle--;
            pvehicle->caxle--;
        } else {
            paxle->pact = CreateXfAct1((ALO *)pvehicle, paxle->pxf, 1, 7, 3, g_2a2dd0);
        }
    }
    for (int igun = 0; igun < pvehicle->cgun; igun++) {
        VEHICLEGUN *pgun = pvehicle->apgun[igun];
        pgun->psm = (SM *)PloFindSwObject_thunk(&g_sw, 1, pgun->oidSm, pvehicle);
        if (pgun->psm == 0)
            goto remove;
        pgun->pxf = PxfFindSo(pvehicle, pgun->oidXf, 6);
        if (pgun->pxf == 0 && pgun->oidXf != -1)
            goto remove;
        pgun->ploMuzzle = (LO *)PloFindSwObject_thunk(&g_sw, 1, pgun->oidMuzzle, pvehicle);
        if (pgun->ploMuzzle == 0 && pgun->oidMuzzle != -1)
            goto remove;
        pgun->sma = PsmaApplySm(pgun->psm, (ALO *)pvehicle, -1, 0);
        if (pgun->pxf != 0)
            pgun->pact = CreateXfAct1((ALO *)pvehicle, pgun->pxf, 1, 7, 3, g_2a2dd0);
        continue;
    remove:
        MoveAb(&pvehicle->apgun[igun], &pvehicle->apgun[igun + 1], (pvehicle->cgun - igun - 1) * sizeof(VEHICLEGUN *));
        igun--;
        pvehicle->cgun--;
    }
    pvehicle->pcrv = PcrvNew(0x2C9, 0x10);
    ReplaceSma(pvehicle->psm, (ALO *)pvehicle, -1, 0, &pvehicle->psma);
    func_001D14C0(pvehicle);
}
