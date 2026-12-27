#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "splicehandles.h"
extern "C" {
CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector);
CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix);
struct CLQ;
CRef *ConstructScriptValueQuadratic(CRef *self, struct CLQ *quadratic);
CRef *ConstructScriptValuePair(CRef *, LM *);
CRef *ConstructScriptValueTriple(CRef *, SMP *);
struct CPair;
CRef *ConstructScriptValueChain(CRef *self, CPair *pair);
struct CProc;
CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure);
CRef *ConstructScriptValueObject(CRef *, BASIC *);
CRef *CopyScriptValue(CRef *, CRef *);
PairHandle *PpairClone(PairHandle *, CPair *, CFrame *, u64);
PROCHANDLE *PprocClone(PROCHANDLE *, CProc *, CFrame *);
void CProc_DeletingDestructor(CProc *, int);
}
extern "C" CRef *CRef_RefClone(CRef *pref, CRef *prefSource, CFrame *pframe, u64 ulArg)
{
    switch (prefSource->m_tagk) {
    case TAGK_Vector:
        ConstructScriptValueVector(pref, prefSource->m_tag.m_pvector);
        return pref;
    case TAGK_Matrix:
        ConstructScriptValueMatrix(pref, prefSource->m_tag.m_pmatrix);
        return pref;
    case TAGK_Clq:
        ConstructScriptValueQuadratic(pref, prefSource->m_tag.m_pclq);
        return pref;
    case TAGK_Lm:
        ConstructScriptValuePair(pref, prefSource->m_tag.m_plm);
        return pref;
    case TAGK_Smp:
        ConstructScriptValueTriple(pref, prefSource->m_tag.m_psmp);
        return pref;
    case TAGK_Pair: {
        PairHandle clone;
        PpairClone(&clone, prefSource->m_tag.m_ppair, pframe, ulArg);
        ConstructScriptValueChain(pref, clone.p);
        return pref;
    }
    case TAGK_Proc: {
        PROCHANDLE clone;
        PprocClone(&clone, prefSource->m_tag.m_pproc, pframe);
        ConstructScriptValueFunction(pref, clone.p);
        CProc *held = clone.p;
        if (held) {
            if (--held->node.cref == 0)
                CProc_DeletingDestructor(held, 3);
        }
        return pref;
    }
    case TAGK_Basic:
        ConstructScriptValueObject(pref, prefSource->m_tag.m_pbasic);
        return pref;
    default:
        CopyScriptValue(pref, prefSource);
        return pref;
    }
}
