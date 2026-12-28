// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"
#include "sly2.h"

QW ConvertAloPos(struct LO *from, struct LO *to, QW position);
void LoadPoFromBrx(void *, struct BufferedStream *);
struct LINK *func_001F8300(struct SO *palo);
extern QW g_2a2dd0;

void LoadStepFromBrx(struct STEPVIEW *pstep, struct BufferedStream *pbis) {
    LoadPoFromBrx(pstep, pbis);
    pstep->posLocal = ConvertAloPos(pstep->psoParent, pstep, g_2a2dd0);
    func_001F8300(pstep);
}
