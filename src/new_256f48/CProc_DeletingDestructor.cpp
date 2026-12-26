#include "splicenodes.h"
extern "C" {
void CPairPtr_Destructor(CPair **, int);
void CRef_Destruct(void *);
void UnlinkPairNode(CPair *);
void UnlinkProcNode(CProc *);
void CFrame_DeletingDestructor(CFrame *, int);
void FreeSlotheapPv(void *, void *);
extern char B_004520A8[];
extern char B_00452120[];
}
extern "C" void CProc_DeletingDestructor(CProc *self, int flags)
{
    CPair *pair = self->ppairCode;
    if (pair != 0) {
        if (--pair->cref == 0) {
            CPairPtr_Destructor(&pair->next, 2);
            CRef_Destruct(&pair->ref);
            UnlinkPairNode(pair);
            FreeSlotheapPv(B_004520A8, pair);
        }
    }
    pair = self->ppairFormals;
    if (pair != 0) {
        if (--pair->cref == 0) {
            CPairPtr_Destructor(&pair->next, 2);
            CRef_Destruct(&pair->ref);
            UnlinkPairNode(pair);
            FreeSlotheapPv(B_004520A8, pair);
        }
    }
    CFrame *frame = self->pframe;
    if (frame != 0) {
        if (--frame->node.cref == 0) CFrame_DeletingDestructor(frame, 3);
    }
    UnlinkProcNode(self);
    if (flags & 1) FreeSlotheapPv(B_00452120, self);
}
