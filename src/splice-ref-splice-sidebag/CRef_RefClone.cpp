#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "splicehandles.h"
extern "C" {
CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector);
CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix);
CRef *ConstructScriptValueQuadratic(CRef *self, struct CLQ *quadratic);
CRef *ConstructScriptValuePair(CRef *, LM *);
CRef *ConstructScriptValueTriple(CRef *, SMP *);
CRef *ConstructScriptValueChain(CRef *self, CPair *pair);
CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure);
CRef *ConstructScriptValueObject(CRef *, BASIC *);
PairHandle *PpairClone(PairHandle *, CPair *, CFrame *, u64);
PROCHANDLE *PprocClone(PROCHANDLE *, CProc *, CFrame *);
}

inline CRef::CRef(VECTOR *pvector) { ConstructScriptValueVector(this, pvector); }
inline CRef::CRef(MATRIX4 *pmatrix) { ConstructScriptValueMatrix(this, pmatrix); }
inline CRef::CRef(CLQ *pclq) { ConstructScriptValueQuadratic(this, pclq); }
inline CRef::CRef(LM *plm) { ConstructScriptValuePair(this, plm); }
inline CRef::CRef(SMP *psmp) { ConstructScriptValueTriple(this, psmp); }
inline CRef::CRef(CPair *ppair) { ConstructScriptValueChain(this, ppair); }
inline CRef::CRef(CProc *pproc) { ConstructScriptValueFunction(this, pproc); }
inline CRef::CRef(BASIC *pbasic) { ConstructScriptValueObject(this, pbasic); }

extern "C" CRef CRef_RefClone(CRef *prefSource, CFrame *pframe, u64 ulArg)
{
    switch (prefSource->m_tagk) {
    case TAGK_Vector:
        return CRef(prefSource->m_tag.m_pvector);
    case TAGK_Matrix:
        return CRef(prefSource->m_tag.m_pmatrix);
    case TAGK_Clq:
        return CRef(prefSource->m_tag.m_pclq);
    case TAGK_Lm:
        return CRef(prefSource->m_tag.m_plm);
    case TAGK_Smp:
        return CRef(prefSource->m_tag.m_psmp);
    case TAGK_Pair: {
        PairHandle clone;
        PpairClone(&clone, prefSource->m_tag.m_ppair, pframe, ulArg);
        return CRef(clone.p);
    }
    case TAGK_Proc: {
        PROCPTR clone;
        PprocClone((PROCHANDLE *)&clone, prefSource->m_tag.m_pproc, pframe);
        return CRef(clone.p);
    }
    case TAGK_Basic:
        return CRef(prefSource->m_tag.m_pbasic);
    default:
        return *prefSource;
    }
}
