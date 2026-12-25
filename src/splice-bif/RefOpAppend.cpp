#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
#define SCRIPT_TAG_EMPTY_LIST 0
extern "C" {
CPair *PpairNew(void);
PairHandle *PpairClone(PairHandle *, int, CFrame *, u64);
void SetTag__4CRef4TAGK(CRef *, int);
void CRef_ConstructPair(CRef *, CPair *);
CRef *CRef_CopyConstruct(CRef *, CRef *);
CRef *bevy_splice_value_list_ref(CRef *, CPair *);
}

// PairHandle (pairhandle.h) without its destructor: retail repeats the release in both arms at the end, where a destructor would share it, so this
// one is released by hand with ReleasePair.
struct ManualPairHandle {
    CPair *p;
    ManualPairHandle() {}
    ManualPairHandle(const ManualPairHandle &); /* declared, never defined, as PairHandle's */
};

// Drops one reference on a pair and frees it on the last.
static inline void ReleasePair(CPair *held)
{
    if (held) {
        if (--held->cref == 0) {
            CPairPtr_Destructor(&held->next, 2);
            held->ref.Decref();
            UnlinkPairNode(held);
            FreeSlotheapPv(&B_004520A8, held);
        }
    }
}

// Script built-in: joins the lists among its arguments end to end into one. Every list but the last is copied; the last is linked as it is.
extern "C" CRef *RefOpAppend(CRef *result, int count, CRef *arguments)
{
    if (arguments->m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        CRef_CopyConstruct(result, arguments);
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
                bevy_splice_value_list_ref(&joined.p->ref, list.p);
            } else {
                PairHandle_Assign(&tail->next, list.p);
            }
            tail = list.p;
            while (tail->next != 0)
                tail = tail->next;
        }
    }
    if (joined.p == 0) {
        SetTag__4CRef4TAGK(result, SCRIPT_TAG_EMPTY_LIST);
        ReleasePair(joined.p);
    } else {
        CRef_ConstructPair(result, joined.p->ref.m_tag.m_ppair);
        ReleasePair(joined.p);
    }
    return result;
}
