/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "tn.h"

void CloneXfm(struct TN *clone, struct TN *source);
struct CRV *PloCloneLo(struct CRV *pcrv, struct SO *psoParent);

void CloneTn(struct TN *clone, struct TN *source) {
    CloneXfm(clone, source);
    clone->pcrv = PloCloneLo(clone->pcrv, clone->psoParent);
}
