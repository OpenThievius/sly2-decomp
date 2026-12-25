// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"

// Makes a new value that holds a list, by its first pair, and counts the reference.
extern "C" CRef *ConstructScriptValueChain(CRef *self, CPair *pair)
{
    self->m_tag.m_ppair = pair;
    self->m_tagk = TAGK_Pair;
    pair->cref++;
    return self;
}
