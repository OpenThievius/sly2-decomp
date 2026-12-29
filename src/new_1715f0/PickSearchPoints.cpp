// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "hbsk.h"
#include "xfm.h"
#include "lm.h"
#include "vectorquad.h"
#include "targetlist.h"
#include "goalsearch.h"

/* an object on the list SW::field_0x3FC0; its class is unknown */
struct SOLISTED {
    u8 unknown_0x0[0x174];
    /* 0x174 */ DLE dle;
};

extern SW g_sw;
#ifdef __mips__
extern DL g_sw_dlTarget, g_sw_dlCrv, g_sw_dlPipe, g_sw_dlXfmObject, g_sw_dlHbsk, g_sw_dlAttachCrv, g_sw_dlAttachCyl, g_sw_dlAttachFlat, B_003E1450;
#else
#define g_sw_dlTarget (g_sw.dlTarget)
#define g_sw_dlCrv (g_sw.dlCrv)
#define g_sw_dlPipe (g_sw.dlPipe)
#define g_sw_dlXfmObject (g_sw.dlXfmObject)
#define g_sw_dlHbsk (g_sw.dlHbsk)
#define g_sw_dlAttachCrv (g_sw.dlAttachCrv)
#define g_sw_dlAttachCyl (g_sw.dlAttachCyl)
#define g_sw_dlAttachFlat (g_sw.dlAttachFlat)
#define B_003E1450 (g_sw.field_0x3FC0)
#endif

extern "C" {
struct LO;
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
int FAddSearchCand(SEARCH *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void FindCrvClosestPointAll(void *, QW, void *, QW *, void *, void *, float *);
float GRandInRange(float, float);
s128 PosLoWorld(LO *plo);
struct SOVIEW;
float RadYawSo(struct SOVIEW *pso);
QW ComputePolarOffset(float, float, float);
void qsort(void *, int, int, int (*)(const void *, const void *));
int func_00172888(const void *, const void *);
extern LM g_lmSearchSpotRad;
extern LM g_lmSearchSpotDistance;
extern const float RO_002A53D0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
}

/* the spot 200 units from posOrigin in the horizontal direction of posCand (along g_2a2da0 when posCand is straight above or below) */
static inline VectorHolder PosSpotToward(QW posOrigin, QW posCand)
{
    QW dpos = VectorSub(posCand, posOrigin);
    QW up = g_2a2dc0;
    QW normalDefault = g_2a2da0;
    QW normal = VectorSub(dpos, VectorScaleX(up, DotProduct(dpos, up)));
    QW length = SqrtX(SquaredLength(normal));
    if (LaneX(length) < 0.0001f)
        normal = normalDefault;
    else
        normal = ScaleByReciprocalX(normal, length);
    VECTORQUAD scale;
    scale.q = VectorFromFloat(200.0f);
    VectorHolder posSpot;
    posSpot.m_q = ScaleAddX(posOrigin, normal, scale.q);
    return posSpot;
}

extern "C" void PickSearchPoints(GOALSEARCH *pgoal)
{
    SEARCH search;
    search.posOrigin = PosLoWorld(pgoal->pstep);
    search.radOrigin = RadYawSo((struct SOVIEW *)pgoal->pstep);
    search.ccand = 0;

    for (TGTOBJB *pcyl = (TGTOBJB *)g_sw_dlAttachCyl.head; pcyl; pcyl = (TGTOBJB *)pcyl->dleTarget.next) {
        QW pos = PosLoWorld((LO *)pcyl);
        VECTORQUAD dpos;
        dpos.q = VectorSub(search.posOrigin, pos);
        dpos.v.z = 0.0f;
        QW normalDefault = g_2a2da0;
        QW normal = SqrtX(SquaredLength(dpos.q));
        QW radius = VectorFromMemory(((ATTACHCYL *)pcyl)->heightOffset); /* heightOffset is read as the cylinder's radius */
        VECTORQUAD scale; /* stored, never read */
        scale.q = radius;
        if (LaneX(normal) < 0.0001f)
            normal = normalDefault;
        else
            normal = ScaleByReciprocalX(dpos.q, normal);
        search.posCand = ScaleAddX(pos, normal, radius);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)g_sw_dlAttachCrv.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTOBJB *p = (TGTOBJB *)g_sw_dlAttachFlat.head; p; p = (TGTOBJB *)p->dleTarget.next) {
        search.posCand = PosLoWorld((LO *)p);
        FAddSearchCand(&search);
    }
    for (HBSK *p = (HBSK *)g_sw_dlHbsk.head; p; p = (HBSK *)p->dle.next) {
        search.posCand = PosLoWorld(p);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)g_sw_dlCrv.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTOBJB *p = (TGTOBJB *)g_sw_dlXfmObject.head; p; p = (TGTOBJB *)p->dleTarget.next) {
        search.posCand = PosLoWorld((LO *)p);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)g_sw_dlPipe.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTXFM *p = (TGTXFM *)g_sw_dlTarget.head; p; p = (TGTXFM *)p->dleList.next) {
        if ((p->grf & 1) && FIsBasicDerivedFrom(p, 0x13)) {
            search.posCand = PosLoWorld(p);
            FAddSearchCand(&search);
        }
    }

    LO *aplo[256];
    int cplo = CploFindSwObjectsByClass(&g_sw, 0x505, 0x23, 0, 256, aplo);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aplo[iplo]);
        FAddSearchCand(&search);
    }
    LO *aploB[32];
    cplo = CploFindSwObjectsByClass(&g_sw, 0x505, 0x67, 0, 32, aploB);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aploB[iplo]);
        FAddSearchCand(&search);
    }
    LO *aploC[128];
    cplo = CploFindSwObjectsByClass(&g_sw, 0x505, 0x1B, 0, 128, aploC);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aploC[iplo]);
        FAddSearchCand(&search);
    }
    for (SOLISTED *p = (SOLISTED *)B_003E1450.head; p; p = (SOLISTED *)p->dle.next) {
        search.posCand = PosLoWorld((LO *)p);
        FAddSearchCand(&search);
    }

    qsort(search.acand, search.ccand, sizeof(SEARCHCAND), func_00172888);

    u32 cspot = 0;
    float rad = 0.0f;
    SEARCHSPOT *pspotPrev = 0;
    for (int icand = 0; icand < search.ccand && cspot < 4; icand++) {
        SEARCHCAND *pcand = &search.acand[icand];
        QW posCand = pcand->pos;
        VectorHolder spot = PosSpotToward(search.posOrigin, posCand);
        QW posSpot = spot.m_q;
        if (pspotPrev && LaneX(SqrtX(SquaredLengthXy(VectorSub(posSpot, pspotPrev->pos)))) < 150.0f)
            continue;
        pspotPrev = pgoal->aspot + cspot;
        rad = pcand->rad;
        cspot++;
        pspotPrev->posLook = posCand;
        pspotPrev->pos = posSpot;
    }

    QW posOrigin = search.posOrigin;
    QW posBehind = VectorAdd(posOrigin, ComputePolarOffset(search.radOrigin + 3.1415927f, -350.0f, 0.0f));
    for (; cspot < 4; cspot++) {
        rad += GRandInRange(g_lmSearchSpotRad.gMin, g_lmSearchSpotRad.gMax);
        float radSpot = rad + search.radOrigin;
        QW pos = VectorAdd(posBehind, ComputePolarOffset(radSpot, GRandInRange(g_lmSearchSpotDistance.gMin, g_lmSearchSpotDistance.gMax), 0.0f));
        SEARCHSPOT *pspot = pgoal->aspot + cspot;
        pspot->pos = pos;
        pspot->posLook = pos;
    }
    pgoal->ispot = 0;
    pgoal->field_0x3C = RO_002A53D0;
}
