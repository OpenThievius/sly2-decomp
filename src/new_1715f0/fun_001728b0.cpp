// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "hbsk.h"
#include "xfm.h"
#include "lm.h"

/* A place to search, one entry of SEARCH: where it is and its heading from the guard's own, 0 to 2 pi (FAddSearchCand). */
struct SEARCHCAND {
    /* 0x0 */ QW pos;
    /* 0x10 */ f32 rad;
    u8 unknown_0x14[0xC];
};

/* The candidates around a guard: FAddSearchCand takes posCand, checks it against posOrigin and appends it to acand. */
struct SEARCH {
    /* 0x0 */ QW posOrigin;
    /* 0x10 */ f32 radOrigin;
    /* 0x14 */ s32 ccand;
    u8 unknown_0x18[0x8];
    /* 0x20 */ SEARCHCAND acand[64];
    /* 0x820 */ QW posCand;
};

/* The listed objects, as BuildJtTargetList has them: the target interface at 0x190 or 0xE0, the list link behind it. */
struct TARGET : TGTDEF {
    /* 0x24 */ DLE dleTarget;
};
struct BASE190 { u8 unknown_0x0[0x190]; };
struct BASEE0 { u8 unknown_0x0[0xE0]; };
struct TGTOBJA : BASE190, TARGET { };
struct TGTOBJB : BASEE0, TARGET { };
struct TGTLOVIEW : XFM {
    /* 0xE0 */ DLE dleList;
    /* 0xE8 */ u32 grf;
};
/* an object of the list B_003E1450 (its class is not recovered) */
struct SOLISTED {
    u8 unknown_0x0[0x174];
    /* 0x174 */ DLE dle;
};
union SEARCHVEC { QW q; VECTOR v; };

extern SW B_003DD490;
#ifdef __mips__
extern DL B_003E13B4, B_003E13C0, B_003E13CC, B_003E13D8, B_003E13E4, B_003E13F0, B_003E13FC, B_003E1408, B_003E1450;
#else
#define B_003E13B4 (B_003DD490.dlTarget)
#define B_003E13C0 (B_003DD490.dlCrv)
#define B_003E13CC (B_003DD490.dlPipe)
#define B_003E13D8 (B_003DD490.dlXfmObject)
#define B_003E13E4 (B_003DD490.dlHbsk)
#define B_003E13F0 (B_003DD490.dlAttachCrv)
#define B_003E13FC (B_003DD490.dlAttachCyl)
#define B_003E1408 (B_003DD490.dlAttachFlat)
#define B_003E1450 (B_003DD490.field_0x3FC0)
#endif

extern "C" {
int CploFindSwObjectsByClass(void *, int, int, int, int, void *);
int FAddSearchCand(SEARCH *);
int FIsBasicDerivedFrom(void *, int);
void FindCrvClosestPointAll(void *, QW, void *, QW *, void *, void *, float *);
float GRandInRange(float, float);
QW PosLoWorld(void *);
float RadYawSo(void *);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
void qsort(void *, int, int, int (*)(const void *, const void *));
int func_00172888(const void *, const void *);
extern LM D_002BE5A8;
extern LM D_002BE5B0;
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
    SEARCHVEC scale;
    scale.q = VectorFromFloat(200.0f);
    VectorHolder posSpot;
    posSpot.m_q = ScaleAddX(posOrigin, normal, scale.q);
    return posSpot;
}

extern "C" void func_001728B0(GOALSEARCH *pgoal)
{
    SEARCH search;
    search.posOrigin = PosLoWorld(pgoal->pstep);
    search.radOrigin = RadYawSo(pgoal->pstep);
    search.ccand = 0;

    for (TGTOBJB *pcyl = (TGTOBJB *)B_003E13FC.head; pcyl; pcyl = (TGTOBJB *)pcyl->dleTarget.next) {
        QW pos = PosLoWorld(pcyl);
        SEARCHVEC dpos;
        dpos.q = VectorSub(search.posOrigin, pos);
        dpos.v.z = 0.0f;
        QW normalDefault = g_2a2da0;
        QW normal = SqrtX(SquaredLength(dpos.q));
        QW radius = VectorFromMemory(((ATTACHCYL *)pcyl)->heightOffset); // the radius; retail: lw rX,off(rY); qmtc2.ni rX
        SEARCHVEC scale; // retail stores the scale (0x840($sp)) and does not read it back
        scale.q = radius;
        if (LaneX(normal) < 0.0001f)
            normal = normalDefault;
        else
            normal = ScaleByReciprocalX(dpos.q, normal);
        search.posCand = ScaleAddX(pos, normal, radius);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)B_003E13F0.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTOBJB *p = (TGTOBJB *)B_003E1408.head; p; p = (TGTOBJB *)p->dleTarget.next) {
        search.posCand = PosLoWorld(p);
        FAddSearchCand(&search);
    }
    for (HBSK *p = (HBSK *)B_003E13E4.head; p; p = (HBSK *)p->dle.next) {
        search.posCand = PosLoWorld(p);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)B_003E13C0.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTOBJB *p = (TGTOBJB *)B_003E13D8.head; p; p = (TGTOBJB *)p->dleTarget.next) {
        search.posCand = PosLoWorld(p);
        FAddSearchCand(&search);
    }
    for (TGTOBJA *p = (TGTOBJA *)B_003E13CC.head; p; p = (TGTOBJA *)p->dleTarget.next) {
        FindCrvClosestPointAll(p, search.posOrigin, 0, &search.posCand, 0, 0, 0);
        FAddSearchCand(&search);
    }
    for (TGTLOVIEW *p = (TGTLOVIEW *)B_003E13B4.head; p; p = (TGTLOVIEW *)p->dleList.next) {
        if ((p->grf & 1) && FIsBasicDerivedFrom(p, 0x13)) {
            search.posCand = PosLoWorld(p);
            FAddSearchCand(&search);
        }
    }

    LO *aplo[256];
    int cplo = CploFindSwObjectsByClass(&B_003DD490, 0x505, 0x23, 0, 256, aplo);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aplo[iplo]);
        FAddSearchCand(&search);
    }
    LO *aploB[32];
    cplo = CploFindSwObjectsByClass(&B_003DD490, 0x505, 0x67, 0, 32, aploB);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aploB[iplo]);
        FAddSearchCand(&search);
    }
    LO *aploC[128];
    cplo = CploFindSwObjectsByClass(&B_003DD490, 0x505, 0x1B, 0, 128, aploC);
    for (int iplo = 0; iplo < cplo; iplo++) {
        search.posCand = PosLoWorld(aploC[iplo]);
        FAddSearchCand(&search);
    }
    for (SOLISTED *p = (SOLISTED *)B_003E1450.head; p; p = (SOLISTED *)p->dle.next) {
        search.posCand = PosLoWorld(p);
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
    QW posBehind = VectorAdd(posOrigin, SetVectorCylind__FP6VECTORfff(search.radOrigin + 3.1415927f, -350.0f, 0.0f));
    for (; cspot < 4; cspot++) {
        rad += GRandInRange(D_002BE5A8.gMin, D_002BE5A8.gMax);
        float radSpot = rad + search.radOrigin;
        QW pos = VectorAdd(posBehind, SetVectorCylind__FP6VECTORfff(radSpot, GRandInRange(D_002BE5B0.gMin, D_002BE5B0.gMax), 0.0f));
        SEARCHSPOT *pspot = pgoal->aspot + cspot;
        pspot->pos = pos;
        pspot->posLook = pos;
    }
    pgoal->ispot = 0;
    pgoal->field_0x3C = RO_002A53D0;
}
