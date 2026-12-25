#include "cref.h"

s32 func_00210A98();

// Script built-in: func_00210A98's result, as an int.
CRef *GetScriptCurrentLevelTableEntry(CRef *result) {
    result->m_tag.m_n = func_00210A98();
    result->m_tagk = TAGK_S32;
    return result;
}
