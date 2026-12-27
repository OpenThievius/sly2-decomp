#include "sly2.h"
#include "cref.h"
#include "manualpairhandle.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
PairHandle *PpairClone(PairHandle *, int, CFrame *, u64);
struct CPair;
CRef *ConstructScriptValueChain(CRef *self, CPair *pair);
CRef *CopyScriptValue(CRef *, CRef *);
CRef *SetScriptValueChain(CRef *, CPair *);
}

// Script built-in: joins the lists among its arguments end to end into one. Every list but the last is copied; the last is linked as it is.
extern "C" CRef *AppendScriptLists(CRef *result, int count, CRef *arguments)
{
    if (arguments->m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        CopyScriptValue(result, arguments);
        return result;
    }
    CPair *tail;
    ManualPairHandle joined; /* a pair whose value is the joined list */
    joined.p = 0;
    for (CPair *node = arguments->m_tag.m_ppair; node != 0; node = node->next) {
        if (node->ref.m_tagk == TAGK_Pair) {
            PairHandle list;
            list.p = 0;
            if (node->next != 0) {
                PairHandle clone;
                PpairClone(&clone, node->ref.m_tag.m_n, 0, 0);
                PairHandle_Assign(&list.p, clone.p);
            } else {
                PairHandle_Assign(&list.p, node->ref.m_tag.m_ppair);
            }
            if (joined.p == 0) {
                PairHandle_Assign(&joined.p, PpairNew());
                SetScriptValueChain(&joined.p->ref, list.p);
            } else {
                PairHandle_Assign(&tail->next, list.p);
            }
            tail = list.p;
            while (tail->next != 0)
                tail = tail->next;
        }
    }
    if (joined.p == 0) {
        result->SetTag(SCRIPT_TAG_EMPTY_LIST);
        ReleasePair(joined.p);
    } else {
        ConstructScriptValueChain(result, joined.p->ref.m_tag.m_ppair);
        ReleasePair(joined.p);
    }
    return result;
}
