#include "sly2.h"
#include "cref.h"

// Makes the value a bool and drops what it held.
CRef &CRef::SetBool(int value)
{
    Decref();
    m_tag.m_bool = value;
    m_tagk = TAGK_Bool;
    return *this;
}
