// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "nearqw.h"
#include "ps2inline.h"
#include "sly2.h"
extern "C" {
void SetAmbGrf(AMB *, int, int);
}
extern QW g_2a2dd0;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo)
{
    pamb->palo = palo;
    if (palo != 0) {
        SetAmbGrf(pamb, AMB_GRF_POSITIONAL, AMB_GRF_POSITIONAL);
        return;
    }
    if (Near3(g_2a2dd0, pamb->pos))
        SetAmbGrf(pamb, AMB_GRF_POSITIONAL, 0);
}
