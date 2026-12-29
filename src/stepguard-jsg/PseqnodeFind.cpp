// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "jsg.h"
#include "seqnode.h"


extern "C" SEQNODE *PseqnodeFind(JSG *pjsg, int key, SEQNODE *pseqnodeSkip) {
    CListWalk walk(&pjsg->dlSeqnode);
    for (SEQNODE *pseqnode = (SEQNODE *)pjsg->dlSeqnode.head; pseqnode != 0; pseqnode = (SEQNODE *)pseqnode->dleJsg.next) {
        if (pseqnode != pseqnodeSkip && pseqnode->precFirst->arg[0].n == key)
            return pseqnode;
    }
    return 0;
}
