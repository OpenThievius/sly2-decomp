#include "types.h"
#include "so.h"
#include "xf.h"
#include "vu0inline.h"

extern "C" QW VecVelocityAtPos(SO *pso, QW *pvel, QW pos) {
    QW relative = VectorSub(pos, pso->pxfAngular->matWorld.row[3]);
    QW product = CrossProduct(pvel[1], relative);
    return VectorAdd(pvel[0], product);
}
