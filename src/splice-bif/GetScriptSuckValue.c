#include "cref.h"

f32 GetSuck(void *);
extern s32 B_002DE578;

// Script built-in: the difficulty system's "suck" value (GetSuck), as a float.
CRef *GetScriptSuckValue(CRef *result) {
    result->m_tag.m_g = GetSuck(&B_002DE578);
    result->m_tagk = TAGK_F32;
    return result;
}
