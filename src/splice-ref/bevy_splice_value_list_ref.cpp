// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "timedcall.h"

// Makes the value a list, by its first pair, counts the reference and drops what the value held.
extern "C" CRef *bevy_splice_value_list_ref(CRef *self, CPair *pair)
{
    pair->cref++;
    self->Decref();
    self->m_tag.m_ppair = pair;
    self->m_tagk = TAGK_Pair;
    return self;
}
