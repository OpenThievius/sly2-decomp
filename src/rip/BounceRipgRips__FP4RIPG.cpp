// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "oxa.h"
#include "geom.h"
#include "lsg.h"
#include "alloc.h"
#include "clock.h"

#define CLASS_ID_LIQUID_VOLUME 0x59
#define RIPG_KIND_COLLIDING 1               /* an owner whose effects collide */
#define OXA_FLAG_IGNORED 4                  /* a body effects pass through */
#define GEOM_FLAG_LIQUID_ONLY (0x8000L << 33) /* a shape tested only when a liquid volume owns it */
#define GEOM_FLAG_NO_BSP (0x8000L << 34)      /* a shape without a tree to prune */
#define PRUNED_NODES_MAX 0x1555
#define CLIP_SPANS_MAX 4

/* a node of a shape's BSP; PruneBsp copies the ones a sphere reaches */
struct BSP {
    BSP *pbspNeg;
    BSP *pbspPos;
    void *ppln;
};

/* a RIP with the virtual after RIP's own: told of a shape it runs into, it returns whether that ended its move */
struct BOUNCERIP : RIP {
    virtual int Bounce(GEOM *pgeom, QW pos, QW normal);
};

extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
int ClsgClipEdgeToObjectPruned(GEOM *, BSP *, QW, QW, int, LSG *);
int FIsBasicDerivedFrom(SO *, int);
int FIsDlEmpty__FP2DL(DL *);
int PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *, BSP *, QW, float, int *, BSP **);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
}

/* takes room for `count` elements of `size` bytes from the current stack frame */
static inline void *PvAllocStack(int count, int size, int alignment)
{
    ALLOCREQ request;
    request.cb = count * size;
    request.cbAlign = alignment;
    return PvAllocStackImpl__Fi(&request);
}

/* Tests the path each started effect took in the last step against the shapes of every body its owner touches, and tells it of the first
   ones it ran into. */
extern "C" void BounceRipgRips__FP4RIPG(RIPG *owner)
{
    if (owner->kind != RIPG_KIND_COLLIDING)
        return;
    for (OX *contact = owner->poxa->first; contact != 0; contact = contact->next) {
        OXA *body = contact->pso->poxa;
        if (body->grf & OXA_FLAG_IGNORED)
            continue;
        int isLiquid = FIsBasicDerivedFrom(body->owner, CLASS_ID_LIQUID_VOLUME);
        DLI shapeIterator;
        PushDli(&shapeIterator, &contact->pso->poxa->dlGeom);
        for (GEOM *shape = (GEOM *)PvStep(&shapeIterator); shape != 0; shape = (GEOM *)PvStep(&shapeIterator)) {
            if ((shape->grf & GEOM_FLAG_LIQUID_ONLY) && !isLiquid)
                continue;
            char frame[16];
            CStackFrame_Construct(frame);
            BSP *prunedNodes[1];
            long flags = shape->grf;
            prunedNodes[0] = 0;
            if (!(flags & GEOM_FLAG_NO_BSP)) {
                int shapeNodeCount = shape->bsp.field_0x4;
                int nodesMax = PRUNED_NODES_MAX;
                if (shapeNodeCount <= PRUNED_NODES_MAX - 1)
                    nodesMax = shapeNodeCount;
                int nodeCount = nodesMax;
                prunedNodes[0] = (BSP *)PvAllocStack(nodesMax, sizeof(BSP), 0x10);
                if (PruneBsp__FP3BSPP6VECTORfPP3BSP(shape->bsp.absp, (BSP *)0x7FFFFFFF, owner->poxa->posCenter, owner->poxa->sRadius, &nodeCount, prunedNodes) != 2) {
                    CStackFrame_Destructor(frame, 2);
                    continue;
                }
                prunedNodes[0]--;
            }
            DLI effectIterator;
            PushDli(&effectIterator, &owner->rips);
            for (BOUNCERIP *effect = (BOUNCERIP *)PvStep(&effectIterator); effect != 0; effect = (BOUNCERIP *)PvStep(&effectIterator)) {
                if (g_2dded0.t <= effect->tStart)
                    continue;
                LSG spans[CLIP_SPANS_MAX];
                int spanCount = ClsgClipEdgeToObjectPruned(shape, prunedNodes[0], effect->posPrev, effect->pos, CLIP_SPANS_MAX, spans);
                for (int index = 0; index < spanCount; index++) {
                    if (spans[index].as[0] != 0.0f) {
                        LSG *span = &spans[index];
                        if (effect->Bounce(shape, span->apos[0], span->anormal[0]))
                            break;
                    }
                }
            }
            PopDli(&effectIterator);
            CStackFrame_Destructor(frame, 2);
        }
        PopDli(&shapeIterator);
    }
    if (FIsDlEmpty__FP2DL(&owner->rips))
        owner->Remove();
}
