// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"

struct CRV;
struct CRV;
struct CRV;
float UFromCrvS(struct CRV *pcrv, float s);
void EvaluateCrvFromU(struct CRV *pcrv, float u, QW *ppos, QW *pnormTangent);

void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s) {
    EvaluateCrvFromU(pcrv, UFromCrvS(pcrv, s), ppos, pnormTangent);
}
