#include "cref.h"
struct DIFFICULTY;

float GetSuck(struct DIFFICULTY *pdiff);
extern s32 g_difficulty;

// Script built-in: the difficulty system's "suck" value (GetSuck), as a float.
CRef *GetScriptSuckValue(CRef *result) {
    result->m_tag.m_g = GetSuck(&g_difficulty);
    result->m_tagk = TAGK_F32;
    return result;
}
