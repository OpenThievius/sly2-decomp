#include "sly2.h"
#include "goalpatrol.h"
extern "C" void func_0014A178(PATH *ppath, int kind, int oid)
{
    int cnode = ppath->cnode;
    if (cnode < CPATHNODE_MAX) {
        PATHNODE *pnode = &ppath->anode[cnode];
        pnode->kind = kind;
        pnode->oid = oid;
        ppath->cnode += 1;
    }
}
