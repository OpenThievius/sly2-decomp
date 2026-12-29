// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
/* A pool node of the frame lists (UnlinkFrameNode, LinkFrameNode): word 1 holds its prev/next links, bit 15 is a spare bit. */
struct FRAMENODE {
    s32 unknown_0x0;
    u32 links;
};
extern "C" {
void LinkFrameNode(FRAMENODE *, unsigned *);
void UnlinkFrameNode(FRAMENODE *);
extern unsigned g_pframeRoot;

void RelinkFrameNode(FRAMENODE *pnode) {
    UnlinkFrameNode(pnode);
    LinkFrameNode(pnode, &g_pframeRoot);
    pnode->links |= 0x8000;
}
}
