#include "types.h"
#include "vu0inline.h"
#include "jt.h"
#include "oxa.h"
#include "guard.h"
#ifndef __mips__
#include "sw.h"
extern "C" SW g_sw;
#endif
struct CLIPEDGE { char data[0x180]; };
struct BSPVOLUMEVIEW { u8 unknown_0x0[0xEC]; void *pclip; u8 unknown_0xF0[0x130 - 0xF0]; BSPVOLUMEVIEW *pnext; };
extern "C" {
struct SW;
PO *PpoSwFocusBase(SW *psw);
s32 FSwBinocActive(SW *psw);
struct LO;
s32 FIsLoInWorld(LO *lo);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
QW ConvertAloPos(void *, BSPVOLUMEVIEW *, QW);
int ClsgClipEdgeToBsp(void *, int, QW, QW, int, CLIPEDGE *);
struct VOLUME;
int FVolumeContainsPoint(VOLUME *volume, QW pos);
int func_00154770(LO *ploSensor, JT *pjt);
struct LO;
int FSensorSightBlocked(SENSOR *psensor, LO *plo);
extern SW g_sw;
#ifdef __mips__
extern BSPVOLUMEVIEW *B_003E1480;
#else
#define B_003E1480 (*(BSPVOLUMEVIEW * *)&(*(SW *)&g_sw).dlBsp)
#endif
}

extern "C" int NNextSensorState(SENSOR *psensor, STEP *pobj, int state)
{
    CLIPEDGE clip;
    void *pfocus = PpoSwFocusBase(&g_sw);
    if (pobj == 0 || !FIsLoInWorld(pobj)) {
        state = 0;
    } else if (FIsBasicDerivedFrom(pobj, CID_PO) && pobj->NAlertLevel() == 2) {
        state = 0;
    } else if (FIsBasicDerivedFrom(pobj, CID_JT) && pfocus && FIsBasicDerivedFrom((BASIC *)pfocus, 0x46)) {
        state = 0;
    } else if (FSwBinocActive(&g_sw)) {
        state = 0;
    } else if (psensor->fSuppress) {
        state = 0;
    } else if (FIsBasicDerivedFrom(pobj, CID_JT) && ((JT *)pobj)->field_0x11AC) {
        state = 0;
    } else if (psensor->fForce) {
        state = 1;
    } else {
        QW pos;
        if (FIsBasicDerivedFrom(pobj, 0x33))
            pos = VectorAdd(PosLoWorld(pobj), pobj->posLocal);
        else
            pos = PosLoWorld(pobj);
        for (BSPVOLUMEVIEW *pbsp = B_003E1480; pbsp; pbsp = pbsp->pnext) {
            QW from = ConvertAloPos(0, pbsp, PosSensorOrigin(psensor));
            QW to = ConvertAloPos(0, pbsp, pos);
            if (ClsgClipEdgeToBsp((BSPVOLUMEVIEW *)pbsp->pclip, 0x7FFFFFFF, from, to, 4, &clip) > 0) {
                state = 0;
                goto done;
            }
        }
        switch (state) {
        case 0: {
            OXA *pset = psensor->poxa;
            if (pset) {
                for (OX *pnode = pset->first; pnode; pnode = pnode->next) {
                    if (pnode->pso == pobj) {
                        if (pnode->pxp) {
                            state = 1;
                            goto done;
                        }
                        break;
                    }
                }
            }
            if (!FVolumeContainsPoint((VOLUME *)psensor->pvolume, pos)) {
                state = 0;
            } else if (psensor->field_0xEC && !FVolumeContainsPoint((VOLUME *)psensor->field_0xEC, pos)) {
                state = 0;
            } else if ((psensor->grfSensing & 1) || !func_00154770(psensor, (JT *)pobj)) {
                state = 1;
                if (!(psensor->grfSensing & 2))
                    state = FSensorSightBlocked(psensor, pobj) == 0;
            } else {
                state = 0;
            }
            break;
        }
        case 1:
            if ((void *)psensor->field_0xEC && !FVolumeContainsPoint((VOLUME *)psensor->field_0xEC, pos)) {
                state = 0;
            } else if (!FVolumeContainsPoint((VOLUME *)psensor->pvolume, pos)) {
                state = 2;
            } else if (psensor->grfSensing & 8) {
                if (FSensorSightBlocked(psensor, pobj))
                    state = 0;
            }
            break;
        case 2:
            if ((void *)psensor->field_0xEC && !FVolumeContainsPoint((VOLUME *)psensor->field_0xEC, pos)) {
                state = 0;
            } else if (FVolumeContainsPoint((VOLUME *)psensor->pvolume, pos)) {
                if ((psensor->grfSensing & 2) || !FSensorSightBlocked(psensor, pobj))
                    state = 1;
            } else if (psensor->grfSensing & 8) {
                if (FSensorSightBlocked(psensor, pobj))
                    state = 0;
            }
            break;
        }
    }
done:
    return state;
}
