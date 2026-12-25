#include "cref.h"

s32 IdCurrentLevel();

// Script built-in: the id of the current level.
CRef *GetScriptCurrentLevelId(CRef *result) {
    result->m_tag.m_n = IdCurrentLevel();
    result->m_tagk = TAGK_S32;
    return result;
}
