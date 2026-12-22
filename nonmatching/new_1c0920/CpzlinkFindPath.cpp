#include "sly2.h"
#include "alloc.h"
#include "types.h"
#include "dl.h"
#include "pathzone.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu.h"

/* one pathzone in CpzlinkFindPath's search (0x20 bytes, cleared): state 0 never reached, 1 closed, 2 open */
struct PZSEARCH
{
    /* 0x00 */ PATHZONE *ppathzone;
    /* 0x04 */ PZLINK *plink;       /* the link it was reached through, 0 at the start */
    /* 0x08 */ PZSEARCH *pparent;
    /* 0x0C */ float distance;      /* travelled from the start */
    /* 0x10 */ float estimate;      /* distance plus the straight line to the goal */
    /* 0x14 */ s32 state;
    /* 0x18 */ PZSEARCH *pnext;     /* the DLE of the open or the closed list */
    /* 0x1C */ PZSEARCH *pprev;
};

struct LO;
extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
VU_VECTOR PosLoWorld(void *);
PATHZONE *PpathzoneFindPos(VU_VECTOR, s32);
void AppendDlEntry(DL *, void *);
void RemoveDlEntry(DL *, void *);
void InsertDlEntryBefore(DL *, void *, void *);
int FPzlinkUsable(PZGRAPH *, PZLINK *, void *);
int FPosInPathzone(PATHZONE *, VU_VECTOR, int);
}
void ClearDl(DL *);
void InitDl(DL *, int);
int FIsDlEmpty(DL *);

static inline int Min(int first, int second)
{
    return first < second ? first : second;
}

static inline float Distance(const QW &from, const QW &to)
{
    return LaneXInGeneralRegister(SqrtX(SquaredLength(VectorSubByReference(from, to))));
}

/* moves a pathzone's search record from the open list to the closed one */
static inline void CloseSearch(PZSEARCH *psearch, DL *pdlOpen, DL *pdlClosed)
{
    RemoveDlEntry(pdlOpen, psearch);
    psearch->state = 1;
    AppendDlEntry(pdlClosed, psearch);
}

/* takes a search record out of the list its state says it is in */
static inline void UnlistSearch(PZSEARCH *psearch, DL *pdlOpen, DL *pdlClosed)
{
    switch (psearch->state) {
    case 0:
        break;
    case 1:
        RemoveDlEntry(pdlClosed, psearch);
        break;
    case 2:
        RemoveDlEntry(pdlOpen, psearch);
        break;
    }
}

static inline void *PvAllocStackClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocStackClearImpl__Fi(&req);
}

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocStackImpl__Fi(&req);
}

extern "C" int CpzlinkFindPath(PZGRAPH *graph, void *object, VU_VECTOR posGoal, int fExact, int cplinkMax, PZLINK **applink)
{
    char frame[16];
    CStackFrame_Construct(frame);
    PZSEARCH *asearch = (PZSEARCH *)PvAllocStackClear(graph->cpathzone * sizeof(PZSEARCH));
    int *afUsable = (int *)PvAllocStack(graph->cplink * sizeof(int));
    memset(afUsable, 0xFF, graph->cplink * sizeof(int));
    VU_VECTOR posStart = PosLoWorld(object);
    PATHZONE *ppathzoneStart = PpathzoneFindPos(posStart, 0);
    PATHZONE *ppathzoneGoal = PpathzoneFindPos(posGoal, 0);
    if (ppathzoneStart == 0 || ppathzoneGoal == 0) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    DL dlOpen;
    ClearDl(&dlOpen);
    InitDl(&dlOpen, 0x18);
    DL dlClosed;
    ClearDl(&dlClosed);
    InitDl(&dlClosed, 0x18);
    PZSEARCH *psearch = &asearch[ppathzoneStart->ipathzone];
    psearch->ppathzone = ppathzoneStart;
    StoreLaneXWord(&psearch->estimate, SqrtX(SquaredLength(VectorSub(posStart.m_q, posGoal.m_q))));
    psearch->state = 2;
    AppendDlEntry(&dlOpen, psearch);
    while (!FIsDlEmpty(&dlOpen)) {
        psearch = (PZSEARCH *)dlOpen.head;
        if (fExact) {
            if (psearch->ppathzone == ppathzoneGoal)
                break;
        } else if (FPosInPathzone(psearch->ppathzone, posGoal, 1)) {
            break;
        }
        CloseSearch(psearch, &dlOpen, &dlClosed);
        VectorHolder posCurrent;
        if (psearch->plink)
            posCurrent.m_q = psearch->plink->posB;
        else
            posCurrent.m_q = posStart.m_q;
        PZADJ *padj = &graph->aadj[psearch->ppathzone->ipathzone];
        for (int iadj = 0; iadj < padj->count; iadj++) {
            int iplink = padj->aitem[iadj];
            PZLINK *plink = graph->applink[iplink];
            if (afUsable[iplink] == -1)
                afUsable[iplink] = FPzlinkUsable(graph, plink, object);
            if (!afUsable[iplink])
                continue;
            float distanceLink = Distance(posCurrent.m_q, plink->posA) + Distance(plink->posA, plink->posB);
            PATHZONE *ppathzoneNext = plink->ppathzoneB;
            float distance = psearch->distance + distanceLink;
            float estimate = distance + Distance(plink->posB, posGoal.m_q);
            PZSEARCH *psearchNext = &asearch[ppathzoneNext->ipathzone];
            if (psearchNext->state != 0 && psearchNext->estimate <= estimate)
                continue;
            UnlistSearch(psearchNext, &dlOpen, &dlClosed);
            psearchNext->ppathzone = ppathzoneNext;
            psearchNext->plink = plink;
            psearchNext->distance = distance;
            psearchNext->pparent = psearch;
            psearchNext->estimate = estimate;
            psearchNext->state = 2;
            PZSEARCH *psearchBefore = (PZSEARCH *)dlOpen.head;
            while (psearchBefore) {
                if (psearchBefore->estimate > psearchNext->estimate)
                    break;
                psearchBefore = psearchBefore->pnext;
            }
            InsertDlEntryBefore(&dlOpen, psearchBefore, psearchNext);
        }
    }
    int cplink = 0;
    if (!FIsDlEmpty(&dlOpen)) {
        if (!fExact && !psearch->pparent) {
            applink[0] = 0;
            cplink = 1;
        } else {
            int cstep = 0;
            for (PZSEARCH *pstep = psearch; pstep->pparent; pstep = pstep->pparent)
                cstep++;
            cplink = Min(cstep, cplinkMax);
            for (PZSEARCH *pstep = psearch; pstep->pparent; pstep = pstep->pparent) {
                if (cstep <= cplinkMax)
                    applink[cstep - 1] = pstep->plink;
                cstep--;
            }
        }
    }
    CStackFrame_Destructor(frame, 2);
    return cplink;
}
