#include "cref.h"
#include "clock.h"



CRef *RefOpCurrentTime(CRef *arg0) {
    arg0->m_tag.m_g = g_2dded0.t;
    arg0->m_tagk = TAGK_F32;
    return arg0;
}
