#include "sly2.h"
#include "crv.h"
#include "goalpatrol.h"
#include "sw.h"
extern "C" void PostLoLoad(LO *plo);
extern "C" {
/* func_0014A0A8 takes a PATH under this name */
struct Path : PATH {};
extern SW B_003DD490;
CRV *PcrvNew(int, int);
LO *PloFindSwObject_thunk(SW *, int, int, Path *);
struct LO;
s128 PosLoWorld(LO *plo);
void MeasureCrv(CRV *);
}

extern "C" void func_0014A0A8(Path *ppath)
{
    int inode = 0;
    PostLoLoad((LO *)ppath);
    CRV *pcrv = PcrvNew(0x62C, ppath->cnode);
    ppath->pcrv = pcrv;
    pcrv->ccv = ppath->cnode;
    for (; inode < ppath->cnode; inode++) {
        PATHNODE *pnode = &ppath->anode[inode];
        LO *plo = PloFindSwObject_thunk(&B_003DD490, 4, pnode->oid, ppath);
        pnode->plo = plo;
        if (plo) {
            QW *ppos = (QW *)(inode * sizeof(QW) + (sptr)ppath->pcrv->apos);
            *ppos = PosLoWorld(plo);
        }
    }
    MeasureCrv(ppath->pcrv);
}
