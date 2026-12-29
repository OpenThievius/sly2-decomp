#include "sly2.h"
#include "cref.h"

// Makes the value a built-in function, by its index in the table of built-ins, and drops what it held.
extern "C" CRef *SetScriptValueBuiltin(CRef *self, int builtin)
{
    self->Decref();
    self->m_tag.m_bifk = builtin;
    self->m_tagk = TAGK_Bifk;
    return self;
}
