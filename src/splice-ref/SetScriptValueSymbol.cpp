#include "types.h"
#include "cref.h"

// Makes the value a symbol, by its id, and drops what it held.
CRef *SetScriptValueSymbol(CRef *self, int symbolId)
{
    self->Decref();
    self->m_tag.m_symid = symbolId;
    self->m_tagk = TAGK_Symid;
    return self;
}
