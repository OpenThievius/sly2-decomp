// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "jsg.h"

/* a record of a sequence node's step list: its first argument is the key searched for */
struct SEQNODE_KEY {
    /* 0x0 */ s32 jsgek;
    /* 0x4 */ s32 fAsync;
    u8 unknown_0x8[0x8];
    /* 0x10 */ int key;
};
/* a sequence node (SEQNODE of AddJsgContext_file.cpp), only the members this search reads */
struct SEQNODE {
    u8 unknown_0x0[0x28];
    /* 0x28 */ SEQNODE_KEY *precFirst;
    u8 unknown_0x2C[0xB8];
    /* 0xE4 */ SEQNODE *next;     /* the link of JSG::dlSeqnode */
};

extern "C" SEQNODE *PseqnodeFind(JSG *pjsg, int key, SEQNODE *pseqnodeSkip) {
    CListWalk walk(&pjsg->dlSeqnode);
    for (SEQNODE *pseqnode = (SEQNODE *)pjsg->dlSeqnode.head; pseqnode != 0; pseqnode = pseqnode->next) {
        if (pseqnode != pseqnodeSkip && pseqnode->precFirst->key == key)
            return pseqnode;
    }
    return 0;
}
