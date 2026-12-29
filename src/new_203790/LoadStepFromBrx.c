// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"
#include "sly2.h"
struct SO;
struct LINK;
struct LO;

QW ConvertAloPos(struct LO *from, struct LO *to, QW position);
void LoadPoFromBrx(void *, struct BufferedStream *);
struct LINK *PlinkEnsureSo(struct SO *palo);
extern QW g_2a2dd0;

void LoadStepFromBrx(struct STEPVIEW *pstep, struct BufferedStream *pbis) {
    LoadPoFromBrx(pstep, pbis);
    pstep->posLocal = ConvertAloPos(pstep->psoParent, pstep, g_2a2dd0);
    PlinkEnsureSo(pstep);
}
