// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
struct NODE;
extern "C" {
void LinkSidebagNode(void *pnode, NODE **ppnodeHead);
void UnlinkSidebagNode(SIDEBAG *);
extern NODE *B_002DD2CC;

void RelinkSidebagNode(SIDEBAG *psidebag) {
    UnlinkSidebagNode(psidebag);
    LinkSidebagNode(&psidebag->node, &B_002DD2CC);
    psidebag->node.unused = 1;
}

}
