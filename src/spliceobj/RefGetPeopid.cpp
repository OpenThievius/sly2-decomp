// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
/* The reference cell, 8 bytes: the declared copy constructor makes it a BLKmode aggregate in g++ 2.95 (a 16-byte stack slot,
   returned through memory) as in retail (docs/contributing/exceptions.md "Frames"). */
struct REF { int tagk; void *pv; REF() {} REF(const REF &); };
struct ROW { QW q; };
struct MAT3 { union { QW aq[3]; int an[12]; }; };
struct HMETHOD;
#ifdef __mips__
struct METHOD { int cref; int pad4; BASIC *pbasic; int f0C; int f10; };
typedef int (BASIC::*PMFI)();
typedef float (BASIC::*PMFF)();
typedef QW (BASIC::*PMFV)();
typedef MAT3 *(BASIC::*PMFM)();
typedef void (BASIC::*PMFP)(void *);
typedef REF (BASIC::*PMFR)();
typedef BASIC *(BASIC::*PMFB)(int);
struct EOPID {
    int kind;
    int grf;
    union {
        int ib;
        PMFI pmfi;
        PMFF pmff;
        PMFV pmfv;
        PMFM pmfm;
        PMFP pmfp;
        PMFR pmfr;
    };
    int f10;
    int pad14;
    int f18;
    int pad1C;
    PMFB pmfTarget;
};
#else
/* A host: the method keeps the record's plain function whole (a pointer), and the record is the shared one. */
struct METHOD { int cref; int pad4; BASIC *pbasic; void (*pfnMethod)(); int cArg; };
#include "eopid.h"
#endif
extern char B_00452170[];
extern "C" {
METHOD *PmethodNew(void);
void func_00259CF8(HMETHOD *, METHOD *);
void func_00256120(METHOD *);
void FreeSlotheapPv(void *, void *);
REF *SetScriptValueHostFunction(REF *, METHOD *);
REF *SetScriptValueBool(REF *, int);
REF *SetF32__4CReff(REF *, float);
REF *SetScriptValueInt(REF *, int);
REF *SetScriptValueObject(REF *, void *);
REF *SetScriptValueVectorByValue(REF *, QW);
REF *SetScriptValueVector(REF *, void *);
REF *SetScriptValueQuadratic(REF *, void *);
REF *SetScriptValuePair(REF *, void *);
REF *SetScriptValueTriple(REF *, void *);
void CRef_Destruct(REF *);
REF *CopyScriptValue(REF *, REF *);
void SetTag__4CRef4TAGK(REF *, int);
REF *__as__4CRefRC4CRef(REF *, REF *);
}

struct HMETHOD {
    METHOD *p;
    ~HMETHOD()
    {
        METHOD *pmethod = p;
        if (pmethod != 0 && --pmethod->cref == 0) {
            func_00256120(pmethod);
            FreeSlotheapPv(B_00452170, pmethod);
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
extern "C" REF *RefGetPeopid(REF *result, BASIC *pbasic, EOPID *peopid)
{
    REF ref;
    ref.tagk = -1;
    int grf = peopid->grf;
    if (grf & 1) {
        METHOD *pmethodNew = PmethodNew();
        HMETHOD h;
        func_00259CF8(&h, pmethodNew);
        h.p->pbasic = pbasic;
        h.p->f0C = peopid->f10;
        h.p->f10 = peopid->f18;
        SetScriptValueHostFunction(&ref, h.p);
    } else if (grf & 2) {
        if (grf & 0x2000)
            pbasic = (pbasic->*(peopid->pmfTarget))(1);
        char *pv = (char *)pbasic + peopid->ib;
        switch (peopid->kind) {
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
            SetScriptValueVector(&ref, pv);
            break;
        case 4:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1B);
            CopyMat((MAT3 *)ref.pv, (MAT3 *)pv);
            break;
        case 9:
            SetScriptValueQuadratic(&ref, pv);
            break;
        case 10:
            SetScriptValuePair(&ref, pv);
            break;
        case 11:
            SetScriptValueTriple(&ref, pv);
            break;
        case 13:
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->kind & 0x1000)
                SetScriptValueInt(&ref, *(int *)pv);
            else if (peopid->kind & 0x2000)
                SetScriptValueObject(&ref, *(void **)pv);
            break;
        }
    } else {
        if (grf & 0x2000)
            pbasic = (pbasic->*(peopid->pmfTarget))(1);
        switch (peopid->kind) {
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
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1B);
            {
                MAT3 *pmat = (MAT3 *)ref.pv;
                CopyMat(pmat, (pbasic->*(peopid->pmfm))());
            }
            break;
        case 9:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1C);
            (pbasic->*(peopid->pmfp))(ref.pv);
            break;
        case 10:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1C);
            (pbasic->*(peopid->pmfp))(ref.pv);
            break;
        case 11:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1E);
            (pbasic->*(peopid->pmfp))(ref.pv);
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->kind & 0x8000) {
                REF tmp = (pbasic->*(peopid->pmfr))();
                __as__4CRefRC4CRef(&ref, &tmp);
                CRef_Destruct(&tmp);
            } else if (peopid->kind & 0x1000) {
                SetScriptValueInt(&ref, (pbasic->*(peopid->pmfi))());
            } else if (peopid->kind & 0x2000) {
                SetScriptValueObject(&ref, (void *)(pbasic->*(peopid->pmfi))());
            }
            break;
        }
    }
    CopyScriptValue(result, &ref);
    CRef_Destruct(&ref);
    return result;
}
#else
/* The host form: the shared record (include/eopid.h), its PMF records called as plain functions with the object plus delta (a virtual
   one traps: a host has no retail vtable to index). */
typedef int (*PFNGETI)(void *);
typedef float (*PFNGETF)(void *);
typedef QW (*PFNGETV)(void *);
typedef MAT3 *(*PFNGETM)(void *);
typedef void (*PFNGETP)(void *, void *);
typedef REF (*PFNGETR)(void *);
typedef void *(*PFNGETB)(void *);
extern "C" REF *RefGetPeopid(REF *result, BASIC *pbasic, EOPID *peopid)
{
    REF ref;
    ref.tagk = -1;
    int grf = peopid->grfeopid;
    if (grf & 1) {
        METHOD *pmethodNew = PmethodNew();
        HMETHOD h;
        func_00259CF8(&h, pmethodNew);
        h.p->pbasic = pbasic;
        h.p->pfnMethod = peopid->set.pfnMethod;
        h.p->cArg = peopid->load.cArg;
        SetScriptValueHostFunction(&ref, h.p);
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
            SetScriptValueVector(&ref, pv);
            break;
        case 4:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1B);
            CopyMat((MAT3 *)ref.pv, (MAT3 *)pv);
            break;
        case 9:
            SetScriptValueQuadratic(&ref, pv);
            break;
        case 10:
            SetScriptValuePair(&ref, pv);
            break;
        case 11:
            SetScriptValueTriple(&ref, pv);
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
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1B);
            {
                MAT3 *pmat = (MAT3 *)ref.pv;
                CopyMat(pmat, ((PFNGETM)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            }
            break;
        case 9:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1C);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.pv);
            break;
        case 10:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1C);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.pv);
            break;
        case 11:
            CRef_Destruct(&ref);
            SetTag__4CRef4TAGK(&ref, 0x1E);
            ((PFNGETP)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), ref.pv);
            break;
        case 3:
        case 12:
        case 18:
        case 21:
        case 22:
        default:
            if (peopid->otyp & 0x8000) {
                REF tmp = ((PFNGETR)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic));
                __as__4CRefRC4CRef(&ref, &tmp);
                CRef_Destruct(&tmp);
            } else if (peopid->otyp & 0x1000) {
                SetScriptValueInt(&ref, ((PFNGETI)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            } else if (peopid->otyp & 0x2000) {
                SetScriptValueObject(&ref, ((PFNGETB)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic)));
            }
            break;
        }
    }
    CopyScriptValue(result, &ref);
    CRef_Destruct(&ref);
    return result;
}
#endif
