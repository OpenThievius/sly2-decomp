#include "sly2.h"
#include "types.h"
#include "alloc.h"
#include "oxa.h"
#include "geom.h"
#include "xf.h"
#include "xp.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct SW;
/* the allocators' stack mark: its constructor records the stack top, its destructor (in-charge 2) pops back to it */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};
/* a node of a BSP tree, 12 bytes (as CloneBspc_file.cpp declares it) */
struct BSP {
    BSP *pbspNeg;
    BSP *pbspPos;
    QW *ppln;
};
/* GEOM's BSP block (field_0x68) and its swept-point count (field_0x78) seen as this function reads them: one reader */
struct GEOMBSP {
    u8 unknown_0x0[0x6C];
    /* 0x6C */ s32 cbsp;
    u8 unknown_0x70[0x4];
    /* 0x74 */ BSP *absp;
    /* 0x78 */ s32 cposSwept;
};
#define GRF_GEOM_CUSTOM (0x8000L << 0x21)
#define GRF_GEOM_SPHERE (0x8000L << 0x22)
extern "C" {
extern BSP D_002BBB20;
void *PvAllocStackImpl__Fi(ALLOCREQ *);
s32 PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *pbsp, BSP *pbspMax, QW pos, float radius, s32 *pcbspLeft, BSP **ppbspNext);
int PaloFindWkrAbsorber(SO *, int);
void MarkSoContactsSweptPoints(SW *psw, GEOM *pgeomA, GEOM *pgeomB, XP **ppxp);
void MarkSoContactsSphereSphere(SW *psw, GEOM *pgeomA, GEOM *pgeomB, XP **ppxp);
void MarkSoContactsSphereBsp(SW *psw, GEOM *pgeomSphere, GEOM *pgeomBsp, int cbspPruned, BSP *abspPruned, XP **ppxp);
void MarkSoContactsBspBsp(SW *psw, GEOM *pgeomA, GEOM *pgeomB, int cbspPruned, BSP *abspPruned, BSP *pbspLast, XP **ppxp);
void MarkSoCustomContacts(SW *psw, OXA *poxaRoot, OXA *poxaOwner, GEOM *pgeom, int cbsp, BSP *absp, BSP *pbspLast, XP **ppxp);
void PrependMqList(SW *psw, XP *pxpList, XP **ppxpHead);
XP *CloneMqList(SW *psw, XP *pxp);
}
static inline int MinInt(int first, int second) { return (first < second) ? first : second; }
extern "C" XP *PxpMarkSwContactsRoot(SW *psw, OXA *poxaA, OXA *poxaB)
{
    s32 cbspLeft;
    BSP *pbspNext;
    XP *pxpFirst;
    XP *pxpShared;

    GEOM *pgeomB;
    OXA *poxaSwap = poxaA;
    pxpFirst = 0;
    if (poxaA->sRadius > poxaB->sRadius) {
        poxaA = poxaB;
        poxaB = poxaSwap;
    }
    int cbspMax = 0;
    for (pgeomB = (GEOM *)poxaB->dlGeom.head; pgeomB != 0; pgeomB = pgeomB->pgeomNext) {
        int cbsp = ((GEOMBSP *)pgeomB)->cbsp;
        cbspMax = cbspMax < cbsp ? cbsp : cbspMax;
    }
    CStackFrame frame;
    cbspMax = MinInt(cbspMax, 0x1555);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    req.cb = cbspMax * 0xC;
    preq->cbAlign = 0x10;
    BSP *abspBuffer = (BSP *)PvAllocStackImpl__Fi(preq);
    for (pgeomB = (GEOM *)poxaB->dlGeom.head; pgeomB != 0; pgeomB = pgeomB->pgeomNext) {
        int fAbsorbB = pgeomB->grftak != 0;
        if ((pgeomB->grf & GRF_GEOM_CUSTOM) && !fAbsorbB)
            continue;
        BSP *abspPruned;
        int cbspPruned;
        int prune = 2;
        if ((pgeomB->grf & GRF_GEOM_SPHERE) || (poxaA->grf & 0x20)) {
            pbspNext = 0;
            abspPruned = 0;
            cbspPruned = 0;
        } else {
            cbspLeft = cbspMax;
            pbspNext = abspBuffer;
            abspPruned = abspBuffer;
            prune = PruneBsp__FP3BSPP6VECTORfPP3BSP(((GEOMBSP *)pgeomB)->absp, (BSP *)0x7FFFFFFF, poxaA->posCenter, poxaA->sRadius, &cbspLeft, &pbspNext);
            if (prune == 1)
                continue;
            if (prune == 0) {
                cbspPruned = 0;
                pbspNext = &D_002BBB20;
                abspPruned = &D_002BBB20;
            } else {
                cbspPruned = pbspNext - abspPruned;
                pbspNext--;
            }
        }
        for (GEOM *pgeomA = (GEOM *)poxaA->dlGeom.head; pgeomA != 0; pgeomA = pgeomA->pgeomNext) {
            int fAbsorbA = pgeomA->grftak != 0;
            u64 grfCustomA = pgeomA->grf & GRF_GEOM_CUSTOM;
            if (grfCustomA && !fAbsorbA)
                continue;
            if ((pgeomB->grf & GRF_GEOM_CUSTOM) && grfCustomA)
                continue;
            XP **ppxpFirst = &pxpFirst;
            XP **ppxp = ppxpFirst;
            pxpShared = 0;
            if (fAbsorbB) {
                int fAbsorbs = PaloFindWkrAbsorber(pgeomA->pso, pgeomB->grftak) != 0;
                if (pgeomB->grf & GRF_GEOM_CUSTOM) {
                    ppxp = &pxpShared;
                    if (!fAbsorbs)
                        continue;
                } else if (fAbsorbs) {
                    ppxp = (pgeomA->grf & GRF_GEOM_CUSTOM) ? ppxpFirst : &pxpShared;
                }
            }
            if (fAbsorbA) {
                int fAbsorbs = PaloFindWkrAbsorber(pgeomB->pso, pgeomA->grftak) != 0;
                if (pgeomA->grf & GRF_GEOM_CUSTOM) {
                    ppxp = &pxpShared;
                    if (!fAbsorbs)
                        continue;
                } else if (fAbsorbs) {
                    if (!(pgeomB->grf & GRF_GEOM_CUSTOM))
                        ppxp = &pxpShared;
                }
            }
            XP *pxpBefore = *ppxp;
            if (pgeomA->generationMat != pgeomA->generationBound || pgeomB->generationMat != pgeomB->generationBound) {
                if (pgeomA->cfixed < ((GEOMBSP *)pgeomA)->cposSwept)
                    MarkSoContactsSweptPoints(psw, pgeomA, pgeomB, ppxp);
                if (pgeomB->cfixed < ((GEOMBSP *)pgeomB)->cposSwept)
                    MarkSoContactsSweptPoints(psw, pgeomB, pgeomA, ppxp);
            }
            if (*ppxp == pxpBefore) {
                if (pgeomB->grf & GRF_GEOM_SPHERE) {
                    if (pgeomA->grf & GRF_GEOM_SPHERE)
                        MarkSoContactsSphereSphere(psw, pgeomA, pgeomB, ppxp);
                    else
                        MarkSoContactsSphereBsp(psw, pgeomB, pgeomA, 0, 0, ppxp);
                } else if (pgeomA->grf & GRF_GEOM_SPHERE) {
                    int fUnpruned = 0;
                    if (prune == 0 || 1.0f < LaneX(SquaredLength(VectorSub(pgeomB->pxf->matWorld.row[3], poxaA->posCenter))) ||
                        1.0f < __builtin_fabsf(pgeomB->radius - poxaA->sRadius))
                        fUnpruned = 1;
                    MarkSoContactsSphereBsp(psw, pgeomA, pgeomB, fUnpruned ? 0 : cbspPruned, fUnpruned ? 0 : abspPruned, ppxp);
                } else {
                    MarkSoContactsBspBsp(psw, pgeomA, pgeomB, cbspPruned, abspPruned, pbspNext, ppxp);
                }
            }
            if (pxpShared != 0) {
                int fCloned = 0;
                if (fAbsorbB) {
                    if (pgeomB->grf & GRF_GEOM_CUSTOM) {
                        PrependMqList(psw, pxpShared, &poxaB->pcontact);
                    } else if (!(pgeomA->grf & GRF_GEOM_CUSTOM)) {
                        fCloned = 1;
                        PrependMqList(psw, CloneMqList(psw, pxpShared), &poxaB->pcontact);
                    }
                }
                if (fAbsorbA) {
                    if (pgeomA->grf & GRF_GEOM_CUSTOM) {
                        PrependMqList(psw, pxpShared, &poxaA->pcontact);
                    } else if (!(pgeomB->grf & GRF_GEOM_CUSTOM)) {
                        fCloned = 1;
                        PrependMqList(psw, CloneMqList(psw, pxpShared), &poxaA->pcontact);
                    }
                }
                if (fCloned)
                    PrependMqList(psw, pxpShared, ppxpFirst);
            }
        }
        if (!(pgeomB->grf & GRF_GEOM_CUSTOM))
            MarkSoCustomContacts(psw, poxaA, poxaB, pgeomB, ((GEOMBSP *)pgeomB)->cbsp, ((GEOMBSP *)pgeomB)->absp, ((GEOMBSP *)pgeomB)->absp, &pxpFirst);
    }
    for (GEOM *pgeomA = (GEOM *)poxaA->dlGeom.head; pgeomA != 0; pgeomA = pgeomA->pgeomNext) {
        if (!(pgeomA->grf & GRF_GEOM_CUSTOM))
            MarkSoCustomContacts(psw, poxaB, poxaA, pgeomA, ((GEOMBSP *)pgeomA)->cbsp, ((GEOMBSP *)pgeomA)->absp, ((GEOMBSP *)pgeomA)->absp, &pxpFirst);
    }
    return pxpFirst;
}
