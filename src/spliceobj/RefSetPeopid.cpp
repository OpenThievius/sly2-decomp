#include "sly2.h"
#include "cref.h"
#include "lo.h"
enum OTYP { OTYP_Nil = -1 };
#ifdef __mips__
typedef void (BASIC::*PMFSETN)(int);
typedef void (BASIC::*PMFSETG)(float);
typedef void (BASIC::*PMFSETV)(QW);
typedef void (BASIC::*PMFSETPV)(void *);
typedef BASIC *(BASIC::*PMFTARGET)(int);
struct EOPID {
    OTYP otyp;
    int grf;
    int pad8[2];
    union {
        int ibSet;
        PMFSETN pmfsetn;
        PMFSETG pmfsetg;
        PMFSETV pmfsetv;
        PMFSETPV pmfsetpv;
    };
    int pad18[2];
    PMFTARGET pmfTarget;
};
#else
#include "eopid.h"
#endif
CRef RefSetPvsFromSplice(int cref, CRef *aref, OTYP *aotyp, void **apv);
extern "C" CRef CRef_RefCoerceS32(CRef *pref);
extern "C" CRef CRef_RefCoerceF32(CRef *pref);
#ifdef __mips__
extern "C" CRef RefSetPeopid(BASIC *pbasic, EOPID *peopid, CRef *pref)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    ref.Decref();
    ref.SetTag(TAGK_Void);
    int grf = peopid->grf;
    if (grf & 0x10) {
        if (grf & 0x2000)
            pbasic = (pbasic->*(peopid->pmfTarget))(1);
        void *pv = (char *)pbasic + peopid->ibSet;
        ref = RefSetPvsFromSplice(1, pref, &peopid->otyp, &pv);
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
        {
            int value;
            if (pref->m_tagk == TAGK_S32) {
                value = pref->m_tag.m_n;
            } else {
                CRef refNumber;
                refNumber.m_tagk = TAGK_Nil;
                refNumber = CRef_RefCoerceS32(pref);
                value = refNumber.m_tag.m_n;
            }
            (pbasic->*(peopid->pmfsetn))(value);
        }
            break;
        case 1:
        {
            float value;
            if (pref->m_tagk == TAGK_F32) {
                value = pref->m_tag.m_g;
            } else {
                CRef refFloat;
                refFloat.m_tagk = TAGK_Nil;
                refFloat = CRef_RefCoerceF32(pref);
                value = refFloat.m_tag.m_g;
            }
            (pbasic->*(peopid->pmfsetg))(value);
        }
            break;
        case 0:
            (pbasic->*(peopid->pmfsetn))(pref->m_tag.m_bool);
            break;
        case 2:
            (pbasic->*(peopid->pmfsetv))(*(QW *)pref->m_tag.m_pvector);
            break;
        case 4:
            (pbasic->*(peopid->pmfsetpv))(pref->m_tag.m_pmatrix);
            break;
        case 9:
            (pbasic->*(peopid->pmfsetpv))(pref->m_tag.m_pclq);
            break;
        case 10:
            (pbasic->*(peopid->pmfsetpv))(pref->m_tag.m_plm);
            break;
        case 11:
            (pbasic->*(peopid->pmfsetpv))(pref->m_tag.m_psmp);
            break;
        default:
            if (peopid->otyp & 0x1000)
                (pbasic->*(peopid->pmfsetn))(pref->m_tag.m_n);
            else if (peopid->otyp & 0x2000)
                (pbasic->*(peopid->pmfsetpv))(pref->m_tag.m_pbasic);
            break;
        }
    }
    return ref;
}
#else
/* The host form: the shared record (include/eopid.h), its PMF records called as plain functions with the object plus delta (a virtual
   one traps). */
typedef void (*PFNSETN)(void *, int);
typedef void (*PFNSETG)(void *, float);
typedef void (*PFNSETV)(void *, QW);
typedef void (*PFNSETPV)(void *, void *);
extern "C" CRef RefSetPeopid(BASIC *pbasic, EOPID *peopid, CRef *pref)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    ref.Decref();
    ref.SetTag(TAGK_Void);
    int grf = peopid->grfeopid;
    if (grf & 0x10) {
        if (grf & 0x2000)
            pbasic = (BASIC *)PvTargetFromEopid(peopid, pbasic);
        void *pv = (char *)pbasic + peopid->set.ibSet;
        ref = RefSetPvsFromSplice(1, pref, (OTYP *)&peopid->otyp, &pv);
    } else {
        if (grf & 0x2000)
            pbasic = (BASIC *)PvTargetFromEopid(peopid, pbasic);
        const PMF *ppmf = &peopid->set.pmfSet;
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
        {
            int value;
            if (pref->m_tagk == TAGK_S32) {
                value = pref->m_tag.m_n;
            } else {
                CRef refNumber;
                refNumber.m_tagk = TAGK_Nil;
                refNumber = CRef_RefCoerceS32(pref);
                value = refNumber.m_tag.m_n;
            }
            ((PFNSETN)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), value);
        }
            break;
        case 1:
        {
            float value;
            if (pref->m_tagk == TAGK_F32) {
                value = pref->m_tag.m_g;
            } else {
                CRef refFloat;
                refFloat.m_tagk = TAGK_Nil;
                refFloat = CRef_RefCoerceF32(pref);
                value = refFloat.m_tag.m_g;
            }
            ((PFNSETG)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), value);
        }
            break;
        case 0:
            ((PFNSETN)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_bool);
            break;
        case 2:
            ((PFNSETV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), *(QW *)pref->m_tag.m_pvector);
            break;
        case 4:
            ((PFNSETPV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_pmatrix);
            break;
        case 9:
            ((PFNSETPV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_pclq);
            break;
        case 10:
            ((PFNSETPV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_plm);
            break;
        case 11:
            ((PFNSETPV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_psmp);
            break;
        default:
            if (peopid->otyp & 0x1000)
                ((PFNSETN)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_n);
            else if (peopid->otyp & 0x2000)
                ((PFNSETPV)PfnFromPmf(ppmf))(PvThisFromPmf(ppmf, pbasic), pref->m_tag.m_pbasic);
            break;
        }
    }
    return ref;
}
#endif
