// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "nearqw.h"
#include "ps2inline.h"
#include "sly2.h"
extern "C" {
void SetAmbGrf(AMB *, int, int);
}
extern QW g_2a2dd0;

static inline bool FAmbStarting(AMB *pamb) { return pamb->fPending != 0 || (pamb->grf & AMB_GRF_START) != 0; }
extern "C" void func_001FB0C0(AMB *pamb)
{
    int fReplay = 0;
    if (pamb->voice == 0)
        fReplay = !FAmbStarting(pamb);
    if (!fReplay)
        return;
    int fPaused = pamb->cPause > 0;
    int grf = AMB_GRF_PARAMS | AMB_GRF_START;
    if (fPaused)
        grf = AMB_GRF_PARAMS | AMB_GRF_PAUSE | AMB_GRF_START;
    if (pamb->palo != 0 || !Near3(g_2a2dd0, pamb->pos))
        grf |= AMB_GRF_POSITIONAL;
    SetAmbGrf(pamb, grf, grf);
}
