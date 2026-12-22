// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cg.h"
#include "vu0inline.h"
#include "ps2inline.h"

/* fills in the length of every edge of the graph: the xy distance between its two vertices */
extern "C" void HookupCg__FP2CG(CG *pcg) {
    for (int indexVertex = 0; indexVertex < pcg->ccgv; indexVertex++) {
        CGV *vertex = &pcg->acgv[indexVertex];
        for (int indexLink = 0; indexLink < vertex->cedge; indexLink++) {
            CGVEDGE *link = &vertex->aedge[indexLink];
            QW difference = VectorSub(vertex->pos, link->pcgvTo->pos);
            StoreLaneXWord(&link->dist, SqrtX(SquaredLengthXy(difference)));
        }
    }
}
