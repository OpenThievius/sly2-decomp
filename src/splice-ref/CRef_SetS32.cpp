#include "sly2.h"
#include "cref.h"

// Makes the value an int and drops what it held.
CRef &CRef::SetS32(int value)
{
    Decref();
    m_tag.m_n = value;
    m_tagk = TAGK_S32;
    return *this;
}
