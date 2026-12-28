// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "nearqw.h"
#include "sly2.h"
#include "ps2inline.h"

extern "C" {
void SetAmbGrf(AMB *, int, int);
}
extern QW g_2a2dd0;

extern "C" void SetAmbPos(AMB *pamb, QW pos)
{
    pamb->pos = pos;
    if (!Near3(g_2a2dd0, pos)) {
        SetAmbGrf(pamb, AMB_GRF_POSITIONAL, AMB_GRF_POSITIONAL);
    } else if (pamb->palo == 0) {
        SetAmbGrf(pamb, AMB_GRF_POSITIONAL, 0);
    }
}
