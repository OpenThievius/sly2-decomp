#include "cref.h"

s32 IdWorldCurrentLevel();

// Script built-in: IdWorldCurrentLevel's result, as an int.
CRef *GetScriptCurrentLevelTableEntry(CRef *result) {
    result->m_tag.m_n = IdWorldCurrentLevel();
    result->m_tagk = TAGK_S32;
    return result;
}
