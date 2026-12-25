// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicenodes.h"

// Makes a new value that holds a procedure and counts the reference.
extern "C" CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure)
{
    self->m_tag.m_pproc = procedure;
    self->m_tagk = TAGK_Proc;
    procedure->node.cref++;
    return self;
}
