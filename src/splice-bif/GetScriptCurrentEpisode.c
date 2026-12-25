#include "cref.h"

s32 IEpisodeCurrent();

// Script built-in: the index of the current episode.
CRef *GetScriptCurrentEpisode(CRef *result) {
    result->m_tag.m_n = IEpisodeCurrent();
    result->m_tagk = TAGK_S32;
    return result;
}
