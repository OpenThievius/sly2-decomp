#include "sly2.h"
#include "crv.h"
extern "C" {
struct Node { int kind; int oid; void *plo; };
struct Path { u8 unknown_0x0[0x54]; int cnode; Node *anode; CRV *pcrv; };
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
        Node *pnode = &ppath->anode[inode];
        void *plo = PloFindSwObject_thunk(&B_003DD490, 4, pnode->oid, ppath);
        pnode->plo = plo;
        if (plo) {
            QW *dest = (QW *)((inode << 4) + (sptr)ppath->pcrv->apos);
            *dest = PosLoWorld(plo);
        }
    }
    MeasureCrv(ppath->pcrv);
}
