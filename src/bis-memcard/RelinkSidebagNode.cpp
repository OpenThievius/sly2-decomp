// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
struct NODE;
extern "C" {
void LinkSidebagNode(void *pnode, NODE **ppnodeHead);
void UnlinkSidebagNode(SIDEBAG *);
extern NODE *g_psidebagRoot;

void RelinkSidebagNode(SIDEBAG *psidebag) {
    UnlinkSidebagNode(psidebag);
    LinkSidebagNode(&psidebag->node, &g_psidebagRoot);
    psidebag->node.unused = 1;
}

}
