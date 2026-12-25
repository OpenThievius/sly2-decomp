#include "cref.h"

s32 func_00210B68();

// Script built-in: func_00210B68's result, as an int.
CRef *func_00123BA0(CRef *result) {
    result->m_tag.m_n = func_00210B68();
    result->m_tagk = TAGK_S32;
    return result;
}
