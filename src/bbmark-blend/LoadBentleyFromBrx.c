/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "soproperty.h"

void LoadStepFromBrx(void *pbentley, struct BufferedStream *pbis);
void SetSoProperties(void *pso, s32 count, const SOPROPERTY *pproperties);
extern SOPROPERTY D_002BC390[];

void LoadBentleyFromBrx(void *pbentley, struct BufferedStream *pbis) {
    LoadStepFromBrx(pbentley, pbis);
    SetSoProperties(pbentley, 0x76, D_002BC390);
}
