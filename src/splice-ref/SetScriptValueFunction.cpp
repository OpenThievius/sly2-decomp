#include "cref.h"
#include "splicenodes.h"

// Makes the value a procedure, counts the reference and drops what the value held.
extern "C" CRef *SetScriptValueFunction(CRef *self, CProc *procedure)
{
    procedure->node.cref++;
    self->Decref();
    self->m_tag.m_pproc = procedure;
    self->m_tagk = TAGK_Proc;
    return self;
}
