/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "soproperty.h"

struct SO;
struct STEPVIEW;
struct BufferedStream;

void LoadStepFromBrx(struct STEPVIEW *pstep, struct BufferedStream *pbis);
void SetSoProperties(struct SO *pso, int cproperty, const struct SOPROPERTY *aproperty);
extern SOPROPERTY D_002BC390[];

void LoadBentleyFromBrx(void *pbentley, struct BufferedStream *pbis) {
    LoadStepFromBrx(pbentley, pbis);
    SetSoProperties(pbentley, 0x76, D_002BC390);
}
