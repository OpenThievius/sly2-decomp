// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
struct SLOTHEAP;
struct CPair;
struct PairHandle;
#define SCRIPT_TAG_EMPTY_LIST ((TAGK)0)
#define SHUFFLE_CAPACITY 0x80
extern "C" {
CPair *PpairNew(void);
void ConstructScriptValueChain(CRef *, CPair *);
void CPairPtr_Destructor(PairHandle *, int);
void UnlinkPairNode(CPair *);
void FreeSlotheapPv(SLOTHEAP *, void *);
int NRandInRange(int, int);
void PairHandle_Init(PairHandle *, CPair *);
void PairHandle_Assign(PairHandle *, CPair *);
extern SLOTHEAP B_004520A8;
}
// A counted handle to a pair: PairHandle_Init (0x256C38) is its constructor, PairHandle_Assign (0x256C58) its assignment, and
// the release block retail repeats for each handle is its inline destructor.
struct PairHandle {
    CPair *p;
    PairHandle() : p(0) {}
    PairHandle(CPair *pair) { PairHandle_Init(this, pair); }
    PairHandle(const PairHandle &other);
    void operator=(CPair *pair) { PairHandle_Assign(this, pair); }
    ~PairHandle();
};
// timedcall.h's CPair with its link as a handle.
struct CPair { int referenceCount; int unknown_0x4; CRef ref; PairHandle next; };
inline PairHandle::~PairHandle()
{
    CPair *held = p;
    if (held) {
        if (--held->referenceCount == 0) {
            CPairPtr_Destructor(&held->next, 2);
            held->ref.Decref();
            UnlinkPairNode(held);
            FreeSlotheapPv(&B_004520A8, held);
        }
    }
}
// A value made with its tag: cref.h's CRef has no such constructor.
struct TaggedRef : CRef {
    TaggedRef(TAGK tag) { SetTag(tag); }
};
// Script built-in: takes a list used like a deck, its first element the current one, to its next state, as a new list. An empty list among the
// elements marks where the used ones start. While others are left before the marker, the current element moves behind it; otherwise (no marker, or
// one in front) all elements are put in a random order that does not start with the current one, with the marker at the end.
extern "C" CRef *AdvanceScriptShuffledList(CRef *result, int argumentCount, CRef *arguments)
{
    if (arguments->m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        result->SetTag(SCRIPT_TAG_EMPTY_LIST);
    } else if (arguments->m_tagk != TAGK_Pair) {
        result->SetTag(SCRIPT_TAG_EMPTY_LIST);
    } else {
        CRef *items[SHUFFLE_CAPACITY];
        int count = 0;
        int markerIndex = -1;
        for (CPair *node = arguments->m_tag.m_ppair; node != 0; node = node->next.p) {
            if (node->ref.m_tagk == SCRIPT_TAG_EMPTY_LIST)
                markerIndex = count;
            else
                items[count++] = &node->ref;
        }
        int shouldShuffle = count >= 2 && markerIndex < 1;
        if (shouldShuffle) {
            CRef *first = items[0];
            for (int round = 0; round < count; round++) {
                int pick = NRandInRange(0, count - 1);
                CRef *held = items[pick];
                items[pick] = items[round];
                items[round] = held;
            }
            if (items[0] == first) {
                items[0] = items[count - 1];
                items[count - 1] = first;
            }
            markerIndex = count;
        }
        PairHandle head;
        PairHandle *tail = &head;
        CPair *beforeMarker = 0;
        for (int index = 0; index < count; index++) {
            *tail = PpairNew();
            CPair *node = tail->p;
            tail = &node->next;
            node->ref = *items[index];
            if (index == markerIndex - 1)
                beforeMarker = node;
        }
        if (beforeMarker != 0 && beforeMarker != head.p) {
            if (!shouldShuffle) {
                PairHandle *link = &beforeMarker->next;
                PairHandle moved(head.p);
                head = head.p->next.p;
                moved.p->next = link->p;
                *link = moved.p;
            }
            if (head.p != beforeMarker) {
                PairHandle *link = &beforeMarker->next;
                PairHandle marker(PpairNew());
                marker.p->ref = TaggedRef(SCRIPT_TAG_EMPTY_LIST);
                marker.p->next = link->p;
                *link = marker.p;
            }
        }
        ConstructScriptValueChain(result, head.p);
    }
    return result;
}
