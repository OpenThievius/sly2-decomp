/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "spire.h"

enum TNS { TNS_X };

struct LO;
void PostLoLoad(struct LO *plo);
void SetTnTns__FP2TN3TNS(struct TN *ptn, enum TNS tns);

void PostSpireLoad(struct SPIRE *pspire) {
    struct TN *ptn;

    PostLoLoad((struct LO *)pspire);
    ptn = pspire->ptn;
    if (ptn != 0) {
        SetTnTns__FP2TN3TNS(ptn, TNS_X);
    }
}
