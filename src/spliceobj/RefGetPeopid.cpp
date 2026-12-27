// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "cref.h"
#include "splicenodes.h"
#include "cref_api.h"
struct MAT3 { union { QW aq[3]; int an[12]; }; };
struct HMETHOD;
#ifdef __mips__
typedef int (BASIC::*PMFI)();
typedef float (BASIC::*PMFF)();
typedef QW (BASIC::*PMFV)();
typedef MAT3 *(BASIC::*PMFM)();
typedef void (BASIC::*PMFP)(void *);
typedef CRef (BASIC::*PMFR)();
typedef BASIC *(BASIC::*PMFB)(int);
struct EOPID {
    int otyp;
    int grf;
    union {
        int ibGet;
        PMFI pmfi;
        PMFF pmff;
        PMFV pmfv;
        PMFM pmfm;
        PMFP pmfp;
        PMFR pmfr;
    };
    void (*pfnMethod)();
    int pad14;
    int cArg;
    int pad1C;
    PMFB pmfTarget;
};
#else
#include "eopid.h"
#endif
extern char B_00452170[];
struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
CMethod *PmethodNew(void);
void func_00259CF8(HMETHOD *, CMethod *);
void func_00256120(CMethod *);
CRef *SetScriptValueHostFunction(CRef *, CMethod *);
CRef *SetScriptValueBool(CRef *, int);
CRef *SetF32__4CReff(CRef *, float);
CRef *SetScriptValueInt(CRef *, int);
CRef *SetScriptValueObject(CRef *, void *);
CRef *SetScriptValueVector(CRef *self, VECTOR *vector);
CRef *SetScriptValueQuadratic(CRef *self, CLQ *quadratic);
CRef *SetScriptValuePair(CRef *self, LM *range);
CRef *SetScriptValueTriple(CRef *self, SMP *smoothing);
void SetTag__4CRef4TAGK(CRef *, int);
}

struct HMETHOD {
    CMethod *p;
    ~HMETHOD()
    {
        CMethod *pmethod = p;
        if (pmethod != 0 && --pmethod->node.cref == 0) {
            func_00256120(pmethod);
            FreeSlotheapPv((SLOTHEAP *)B_00452170, pmethod);
        }
    }
};
static inline void CopyMat(MAT3 *pdst, MAT3 *psrc)
{
    pdst->aq[0] = psrc->aq[0];
    pdst->aq[1] = psrc->aq[1];
    pdst->aq[2] = psrc->aq[2];
    pdst->an[11] = 0;
    pdst->an[7] = 0;
    pdst->an[3] = 0;
}

#ifdef __mips__
extern "C" CRef RefGetPeopid(BASIC *pbasic, EOPID *peopid)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    int grf = peopid->grf;
    if (grf & 1) {
        CMethod *pmethodNew = PmethodNew();
        HMETHOD hmethod;
        func_00259CF8(&hmethod, pmethodNew);
        hmethod.p->pbasic = pbasic;
        hmethod.p->pfnMethod = peopid->pfnMethod;
        hmethod.p->cArg = peopid->cArg;
        SetScriptValueHostFunction(&ref, hmethod.p);
    } else if (grf & 2) {
        if (grf & 0x2000)
            pbasic = (pbasic->*(peopid->pmfTarget))(1);
        char *pv = (char *)pbasic + peopid->ibGet;
        switch (peopid->otyp) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 23:
            SetScriptValueInt(&ref, *(int *)pv);
            break;
        case 1:
            SetF32__4CReff(&ref, *(float *)pv);
            break;
        case 0:
            SetScriptValueBool(&ref, *(int *)pv != 0);
            break;
        case 2:
            SetScriptValueVector(&ref, (VECTOR *)pv);
            break;
        case 4:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Matrix);
            CopyMat((MAT3 *)ref.m_tag.m_pmatrix, (MAT3 *)pv);
            break;
        case 9:
            SetScriptValueQuadratic(&ref, (CLQ *)pv);
            break;
        case 10:
            SetScriptValuePair(&ref, (LM *)pv);
            break;
        case 11:
            SetScriptValueTriple(&ref, (SMP *)pv);
            break;
        case 13:
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->otyp & 0x1000)
                SetScriptValueInt(&ref, *(int *)pv);
            else if (peopid->otyp & 0x2000)
                SetScriptValueObject(&ref, *(void **)pv);
            break;
        }
    } else {
        if (grf & 0x2000)
            pbasic = (pbasic->*(peopid->pmfTarget))(1);
        switch (peopid->otyp) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 23:
            SetScriptValueInt(&ref, (pbasic->*(peopid->pmfi))());
            break;
        case 1:
            SetF32__4CReff(&ref, (pbasic->*(peopid->pmff))());
            break;
        case 0:
            SetScriptValueBool(&ref, (pbasic->*(peopid->pmfi))() != 0);
            break;
        case 2:
            SetScriptValueVectorByValue(&ref, (pbasic->*(peopid->pmfv))());
            break;
        case 4:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Matrix);
            {
                MAT3 *pmat = (MAT3 *)ref.m_tag.m_pmatrix;
                CopyMat(pmat, (pbasic->*(peopid->pmfm))());
            }
            break;
        case 9:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Clq);
            (pbasic->*(peopid->pmfp))(ref.m_tag.m_pclq);
            break;
        case 10:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Clq);
            (pbasic->*(peopid->pmfp))(ref.m_tag.m_pclq);
            break;
        case 11:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Smp);
            (pbasic->*(peopid->pmfp))(ref.m_tag.m_psmp);
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->otyp & 0x8000) {
                ref = (pbasic->*(peopid->pmfr))();
            } else if (peopid->otyp & 0x1000) {
                SetScriptValueInt(&ref, (pbasic->*(peopid->pmfi))());
            } else if (peopid->otyp & 0x2000) {
                SetScriptValueObject(&ref, (void *)(pbasic->*(peopid->pmfi))());
            }
            break;
        }
    }
    return ref;
}
#else
/* The host form: the shared record (include/eopid.h), its PMF records called as plain functions with the object plus delta (a virtual
   one traps). */
typedef int (*PFNGETI)(void *);
typedef float (*PFNGETF)(void *);
typedef QW (*PFNGETV)(void *);
typedef MAT3 *(*PFNGETM)(void *);
typedef void (*PFNGETP)(void *, void *);
typedef CRef (*PFNGETR)(void *);
typedef void *(*PFNGETB)(void *);
extern "C" CRef RefGetPeopid(BASIC *pbasic, EOPID *peopid)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    int grf = peopid->grfeopid;
    if (grf & 1) {
        CMethod *pmethodNew = PmethodNew();
        HMETHOD hmethod;
        func_00259CF8(&hmethod, pmethodNew);
        hmethod.p->pbasic = pbasic;
        hmethod.p->pfnMethod = peopid->set.pfnMethod;
        hmethod.p->cArg = peopid->load.cArg;
        SetScriptValueHostFunction(&ref, hmethod.p);
    } else if (grf & 2) {
        if (grf & 0x2000)
            pbasic = (BASIC *)PvTargetFromEopid(peopid, pbasic);
        char *pv = (char *)pbasic + peopid->get.ibGet;
        switch (peopid->otyp) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 23:
            SetScriptValueInt(&ref, *(int *)pv);
            break;
        case 1:
            SetF32__4CReff(&ref, *(float *)pv);
            break;
        case 0:
            SetScriptValueBool(&ref, *(int *)pv != 0);
            break;
        case 2:
            SetScriptValueVector(&ref, (VECTOR *)pv);
            break;
        case 4:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Matrix);
            CopyMat((MAT3 *)ref.m_tag.m_pmatrix, (MAT3 *)pv);
            break;
        case 9:
            SetScriptValueQuadratic(&ref, (CLQ *)pv);
            break;
        case 10:
            SetScriptValuePair(&ref, (LM *)pv);
            break;
        case 11:
            SetScriptValueTriple(&ref, (SMP *)pv);
            break;
        case 13:
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->otyp & 0x1000)
                SetScriptValueInt(&ref, *(int *)pv);
            else if (peopid->otyp & 0x2000)
                SetScriptValueObject(&ref, *(void **)pv);
            break;
        }
    } else {
        if (grf & 0x2000)
            pbasic = (BASIC *)PvTargetFromEopid(peopid, pbasic);
        const PMF *ppmf = &peopid->get.pmfGet;
        switch (peopid->otyp) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 23:
            SetScriptValueInt(&ref, ((PFNGETI)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            break;
        case 1:
            SetF32__4CReff(&ref, ((PFNGETF)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            break;
        case 0:
            SetScriptValueBool(&ref, ((PFNGETI)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)) != 0);
            break;
        case 2:
            SetScriptValueVectorByValue(&ref, ((PFNGETV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            break;
        case 4:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Matrix);
            {
                MAT3 *pmat = (MAT3 *)ref.m_tag.m_pmatrix;
                CopyMat(pmat, ((PFNGETM)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            }
            break;
        case 9:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Clq);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.m_tag.m_pclq);
            break;
        case 10:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Clq);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.m_tag.m_pclq);
            break;
        case 11:
            ref.Decref();
            SetTag__4CRef4TAGK(&ref, TAGK_Smp);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.m_tag.m_psmp);
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->otyp & 0x8000) {
                ref = ((PFNGETR)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic));
            } else if (peopid->otyp & 0x1000) {
                SetScriptValueInt(&ref, ((PFNGETI)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            } else if (peopid->otyp & 0x2000) {
                SetScriptValueObject(&ref, ((PFNGETB)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            }
            break;
        }
    }
    return ref;
}
#endif
