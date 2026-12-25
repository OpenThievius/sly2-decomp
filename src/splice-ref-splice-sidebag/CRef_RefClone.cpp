#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct Frame;
struct SLOTHEAP;
/* Counted handles. A declared copy constructor makes each a BLKmode aggregate in g++ 2.95, so the two case-scoped handles share
   one 16-byte stack slot as in retail (docs/contributing/exceptions.md "Frames"). */
struct HP { CPair *p; HP() {} HP(const HP &); };
struct Proc { int cref; };
struct ProcHandle { Proc *p; ProcHandle() {} ProcHandle(const ProcHandle &); };
extern "C" {
CRef *ConstructScriptValueVector(CRef *, void *);
CRef *ConstructScriptValueMatrix(CRef *, void *);
CRef *ConstructScriptValueQuadratic(CRef *, void *);
CRef *ConstructScriptValuePair(CRef *, void *);
CRef *ConstructScriptValueTriple(CRef *, void *);
void ConstructScriptValueChain(CRef *, CPair *);
void ConstructScriptValueFunction(CRef *, Proc *);
CRef *ConstructScriptValueObject(CRef *, void *);
CRef *CopyScriptValue(CRef *, CRef *);
HP *PpairClone(HP *, void *, Frame *, u64);
Proc * *PprocClone(Proc **, void *, Frame *);
void CPairPtr_Destructor(CPair **, int);
void UnlinkPairNode(CPair *);
void FreeSlotheapPv(SLOTHEAP *, void *);
void CProc_DeletingDestructor(Proc *, int);
extern SLOTHEAP B_004520A8;
}
extern "C" CRef *CRef_RefClone(CRef *pref, CRef *ref, Frame *pframe, u64 ulArg)
{
    switch (ref->m_tagk) {
    case TAGK_Vector:
        ConstructScriptValueVector(pref, (void *)ref->m_tag.m_n);
        return pref;
    case TAGK_Matrix:
        ConstructScriptValueMatrix(pref, (void *)ref->m_tag.m_n);
        return pref;
    case TAGK_Clq:
        ConstructScriptValueQuadratic(pref, (void *)ref->m_tag.m_n);
        return pref;
    case TAGK_Lm:
        ConstructScriptValuePair(pref, (void *)ref->m_tag.m_n);
        return pref;
    case TAGK_Smp:
        ConstructScriptValueTriple(pref, (void *)ref->m_tag.m_n);
        return pref;
    case TAGK_Pair: {
        HP clone;
        PpairClone(&clone, (void *)ref->m_tag.m_n, pframe, ulArg);
        ConstructScriptValueChain(pref, clone.p);
        CPair *held = clone.p;
        if (held) {
            if (--held->cref == 0) {
                CPairPtr_Destructor(&held->next, 2);
                held->ref.Decref();
                UnlinkPairNode(held);
                FreeSlotheapPv(&B_004520A8, held);
            }
        }
        return pref;
    }
    case TAGK_Proc: {
        ProcHandle clone;
        PprocClone(&clone.p, (void *)ref->m_tag.m_n, pframe);
        ConstructScriptValueFunction(pref, clone.p);
        Proc *held = clone.p;
        if (held) {
            if (--held->cref == 0)
                CProc_DeletingDestructor(held, 3);
        }
        return pref;
    }
    case TAGK_Basic:
        ConstructScriptValueObject(pref, (void *)ref->m_tag.m_n);
        return pref;
    default:
        CopyScriptValue(pref, ref);
        return pref;
    }
}
