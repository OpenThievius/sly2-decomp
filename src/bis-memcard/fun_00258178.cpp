// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
extern "C" {
void LinkSidebagNode(GNODE *, unsigned *);
void UnlinkSidebagNode(SIDEBAG *);
extern unsigned B_002DD2CC;

void func_00258178(SIDEBAG *psidebag) {
    UnlinkSidebagNode(psidebag);
    LinkSidebagNode(&psidebag->node, &B_002DD2CC);
    psidebag->node.unused = 1;
}

}
