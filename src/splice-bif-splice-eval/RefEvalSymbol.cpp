#include "cref.h"
#include "splicenodes.h"

extern "C" CRef RefEvalSymbol(CPair *ppair, CFrame *pframe) {
    CRef ref;

    ref.m_tagk = TAGK_Nil;
    pframe->FFindBinding(ppair->ref.m_tag.m_symid, 1, &ref);
    return ref;
}
