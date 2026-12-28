#include "cref.h"
#include "stepguard.h"
extern "C" CRef *func_002013D8(CRef *, CRef *, int, int, int *, int *);

extern "C" void SetGuardRefLists(STEPGUARD *guard, CRef *candidates, CRef *blockers)
{
    CRef holder;
    holder.m_tagk = TAGK_Nil;
    {
        CRef ref;
        func_002013D8(&ref, candidates, 0x2002, 4, &guard->cploCandidate, (int *)guard->aploCandidate);
        holder = ref;
    }
    {
        CRef ref;
        func_002013D8(&ref, blockers, 0x2002, 4, &guard->cploBlocker, (int *)guard->aploBlocker);
        holder = ref;
    }
}
