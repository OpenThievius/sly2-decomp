#include "types.h"
#include "jsg.h"
#include "seqnode.h"
/* SPDX-License-Identifier: GPL-3.0-or-later */
extern "C" void func_001E0158(JSG *jsg, int v) { SEQNODE *pseqnode = jsg->pseqnodeSplice; if (pseqnode) { if (pseqnode->precCur->jsgek == 9) pseqnode->ploCtx = (LO *)v; } }
