#include "sly2.h"
#include "cref.h"
#include "splicenodes.h"

// Makes the value a method bound to its object, counts the reference and drops what the value held.
extern "C" CRef *SetScriptValueHostFunction(CRef *self, CMethod *method)
{
    ++method->node.cref;
    self->Decref();
    self->m_tag.m_pmethod = method;
    self->m_tagk = TAGK_Method;
    return self;
}
