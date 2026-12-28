/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "tn.h"
struct XFM;

void CloneXfm(struct XFM *pxfmNew, struct XFM *pxfmSrc);
struct LO *PloCloneLo(struct LO *plo, struct SO *psoParent);

void CloneTn(struct TN *clone, struct TN *source) {
    CloneXfm(clone, source);
    clone->pcrv = PloCloneLo(clone->pcrv, clone->psoParent);
}
