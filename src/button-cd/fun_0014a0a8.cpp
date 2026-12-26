#include "sly2.h"
#include "crv.h"
#include "goalpatrol.h"
extern "C" {
/* PATH under its own name, so func_0014A0A8 keeps its symbol */
struct Path : PATH {};
extern char B_003DD490;
void PostLoLoad(Path *);
CRV *PcrvNew(int, int);
void *PloFindSwObject_thunk(char *, int, int, Path *);
QW PosLoWorld(void *);
void MeasureCrv(CRV *);
}

void func_0014A0A8(Path *ppath)
{
    int inode = 0;
    PostLoLoad(ppath);
    CRV *pcrv = PcrvNew(0x62C, ppath->cnode);
    ppath->pcrv = pcrv;
    pcrv->ccv = ppath->cnode;
    for (; inode < ppath->cnode; inode++) {
        PATHNODE *pnode = &ppath->anode[inode];
        void *plo = PloFindSwObject_thunk(&B_003DD490, 4, pnode->field_0x4, ppath);
        pnode->plo = (LO *)plo;
        if (plo) {
            QW *dest = (QW *)((inode << 4) + (sptr)ppath->pcrv->apos);
            *dest = PosLoWorld(plo);
        }
    }
    MeasureCrv(ppath->pcrv);
}
