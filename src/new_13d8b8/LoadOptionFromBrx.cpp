// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bis.h"
#include "dcb.h"
#include "alloc.h"
#include "lo.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "rgba.h"
#include "cstackframe.h"
#include "clq.h"

struct SW;
/* CRef as in include/cref.h, but its default constructor sets the tag to TAGK_Nil */
union TAG { int m_n; float m_g; void *m_pv; };
struct CRef {
    int m_tagk;
    TAG m_tag;
    CRef() { m_tagk = -1; }
    CRef(const CRef &ref);
    ~CRef() { Decref(); }
    CRef &operator=(const CRef &ref);
    void Decref();
};
struct ARYS16 { int c; void *pv; };

typedef BASIC *(BASIC::*PMFGET)(int fCreate);
typedef void (BASIC::*PMFINT)(int n);
typedef void (BASIC::*PMFFLOAT)(float g);
typedef void (BASIC::*PMFVECTOR)(QW vec);
typedef void (BASIC::*PMFPV)(void *pv);
typedef CRef (*PFNARGS)(BASIC *pbasic, int cref, CRef *aref);

/* an option record, this file's view of EOPID (include/eopid.h). grfeopid: 0x401 calls a function with the loaded arguments (the one at
   0x8 with 0x400), 0x90 stores at an offset in the object, else the setter at 0x10 (0x18 with 0x100) is called; 0x2000 works on the
   object pmfGet returns */
struct EOPID {
    /* 0x00 */ u32 otyp;
    /* 0x04 */ u32 grfeopid;
    /* 0x08 */ PFNARGS pfnArgsSet;
    /* 0x0C */ u32 unknown_0xC;
    /* 0x10 */ union { PMFINT pmfSet; PFNARGS pfnArgs; int ibSet; };
    /* 0x18 */ union { PMFINT pmfSetAlt; int ib; int cArg; };
    /* 0x20 */ PMFGET pmfGet;
};

struct OPTCALL { int oid; PMFINT pmf; };

extern "C" {
CRef LoadRefFromBrx(int otyp, BufferedStream *pbis);
CRef RefSetArgListFromPvs(int cpv, int *aotyp, void **apv);
MATRIX3Q LoadRotateMatrix(QW vec);
void FilterColorRgba8_1ed278(RGBA *prgba);
void *AllocateZeroedFrontMemory(ALLOCREQ *preq);
void *AllocateZeroedBackMemory(ALLOCREQ *preq);
void ReadBufferedStreamBytes(BufferedStream *pbis, int cb, void *pv);
OPTSET *func_00210120(SW *psw);
DCB *func_001A5D58(LO *plo);
void DcbSetOptionPlo(LO *plo, OPTSET *poptset);
void DcbCallOptionPlo(LO *plo, void *pv);
extern SW B_003DD490;
}

static inline void *PvAllocSwClear(int cb, int cbAlign = 0x10)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = cbAlign;
    return AllocateZeroedFrontMemory(&req);
}
static inline void *PvAllocStackClear(int cb, int cbAlign = 0x10)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = cbAlign;
    return AllocateZeroedBackMemory(&req);
}
extern "C" void LoadOptionFromBrx(BASIC *const pbasic, EOPID *peopid, unsigned int grfopt, BufferedStream *pbis)
{
    LO *plo = (LO *)pbasic;
    if (grfopt & 0x401) {
        CRef aref[32];
        int cref = peopid->cArg;
        for (int iref = 0; iref < cref; iref++) {
            int otyp = pbis->ReadU16();
            if (otyp & 0x8000) {
                CRef arefArg[16];
                int aotyp[16];
                void *apv[16];
                otyp &= ~0x8000;
                int cpv = pbis->ReadU8();
                for (int ipv = 0; ipv < cpv; ipv++) {
                    arefArg[ipv] = LoadRefFromBrx(otyp, pbis);
                    apv[ipv] = &arefArg[ipv].m_tag;
                    aotyp[ipv] = otyp;
                }
                aref[iref] = RefSetArgListFromPvs(cpv, aotyp, apv);
            } else {
                aref[iref] = LoadRefFromBrx(otyp, pbis);
            }
        }
        if (grfopt & 0x400) {
            peopid->pfnArgsSet(pbasic, cref, aref);
        } else {
            peopid->pfnArgs(pbasic, cref, aref);
        }
    } else if (grfopt & 0x90) {
        void *pv;
        if (grfopt & 0x2000) {
            PMFGET pmfGet = peopid->pmfGet;
            pv = (char *)(pbasic->*pmfGet)(1) + peopid->ib;
        } else {
            pv = (char *)pbasic + peopid->ib;
        }
        switch (peopid->otyp) {
        case 0:
            *(u8 *)pv = pbis->ReadU8();
            break;
        case 5:
        case 6:
            *(int *)pv = pbis->ReadS32();
            break;
        case 1:
            *(float *)pv = pbis->ReadFloat();
            break;
        case 10:
            ((float *)pv)[0] = pbis->ReadFloat();
            ((float *)pv)[1] = pbis->ReadFloat();
            break;
        case 2:
        case 9:
        case 11:
            ((float *)pv)[0] = pbis->ReadFloat();
            ((float *)pv)[1] = pbis->ReadFloat();
            ((float *)pv)[2] = pbis->ReadFloat();
            break;
        case 3:
        case 12:
            ((float *)pv)[0] = pbis->ReadFloat();
            ((float *)pv)[1] = pbis->ReadFloat();
            ((float *)pv)[2] = pbis->ReadFloat();
            ((float *)pv)[3] = pbis->ReadFloat();
            break;
        case 13: {
            RGBA rgba;
            *(u32 *)&rgba = pbis->ReadU32();
            FilterColorRgba8_1ed278(&rgba);
            *(u32 *)pv = *(u32 *)&rgba;
            break;
        }
        case 4: {
            VECTOR vec;
            vec.x = pbis->ReadFloat();
            vec.y = pbis->ReadFloat();
            vec.z = pbis->ReadFloat();
            *(MATRIX3Q *)pv = LoadRotateMatrix(*(QW *)&vec);
            break;
        }
        case 22: {
            ARYS16 *pary = (ARYS16 *)pv;
            int cElement = pbis->ReadU16();
            pary->c = cElement;
            pary->pv = PvAllocSwClear(cElement * 2);
            ReadBufferedStreamBytes(pbis, pary->c * 2, pary->pv);
            break;
        }
        case 7:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 23:
            *(int *)pv = pbis->ReadS16();
            break;
        default:
            switch ((int)(peopid->otyp & ~0x8000) >> 12) {
            case 1:
                *(u32 *)pv = pbis->ReadU32();
                break;
            case 2:
                if (grfopt & 0x80) {
                    int oid = pbis->ReadS32();
                    OPTSET *poptset = func_00210120(&B_003DD490);
                    poptset->oid = oid;
                    poptset->ib = (char *)pv - (char *)pbasic;
                    DCB *pdcb = func_001A5D58(plo);
                    pdcb->pv = poptset;
                    pdcb->pfn = (void (*)(LO *, void *))DcbSetOptionPlo;
                } else {
                    OPTSET optset;
                    optset.oid = pbis->ReadS32();
                    optset.ib = peopid->ibSet;
                    DcbSetOptionPlo(plo, &optset);
                }
                break;
            }
            break;
        }
    } else {
        BASIC *pbasicSet;
        if (grfopt & 0x2000) {
            PMFGET pmfGet = peopid->pmfGet;
            pbasicSet = (pbasic->*pmfGet)(1);
        } else {
            pbasicSet = pbasic;
        }
        PMFINT pmf;
        if (grfopt & 0x100) {
            pmf = peopid->pmfSetAlt;
        } else {
            pmf = peopid->pmfSet;
        }
        switch (peopid->otyp) {
        case 0:
            (pbasicSet->*pmf)(pbis->ReadU8());
            break;
        case 5:
        case 6:
            (pbasicSet->*pmf)(pbis->ReadS32());
            break;
        case 1:
            (pbasicSet->*(PMFFLOAT)pmf)(pbis->ReadFloat());
            break;
        case 10: {
            LM lm;
            lm.gMin = pbis->ReadFloat();
            lm.gMax = pbis->ReadFloat();
            (pbasicSet->*(PMFPV)pmf)(&lm);
            break;
        }
        case 9: {
            float g0 = pbis->ReadFloat();
            float g1 = pbis->ReadFloat();
            float g2 = pbis->ReadFloat();
            CLQ clq;
            clq.g0 = g0;
            clq.g1 = g1;
            clq.g2 = g2;
            (pbasicSet->*(PMFPV)pmf)(&clq);
            break;
        }
        case 11: {
            float x = pbis->ReadFloat();
            float y = pbis->ReadFloat();
            float z = pbis->ReadFloat();
            VECTOR vec;
            vec.x = x;
            vec.y = y;
            vec.z = z;
            (pbasicSet->*(PMFPV)pmf)(&vec);
            break;
        }
        case 2: {
            float x = pbis->ReadFloat();
            float y = pbis->ReadFloat();
            float z = pbis->ReadFloat();
            VECTOR vec;
            QW qw = VectorFromFloats3(x, y, z);
            *(QW *)&vec = qw;
            (pbasicSet->*(PMFVECTOR)pmf)(qw);
            break;
        }
        case 12: {
            float x = pbis->ReadFloat();
            float y = pbis->ReadFloat();
            float z = pbis->ReadFloat();
            float w = pbis->ReadFloat();
            VECTOR vec;
            vec.x = x;
            vec.y = y;
            vec.z = z;
            vec.w = w;
            (pbasicSet->*(PMFPV)pmf)(&vec);
            break;
        }
        case 3: {
            float x = pbis->ReadFloat();
            float y = pbis->ReadFloat();
            float z = pbis->ReadFloat();
            float w = pbis->ReadFloat();
            VECTOR vec;
            QW qw = VectorFromFloats4(x, y, z, w);
            *(QW *)&vec = qw;
            (pbasicSet->*(PMFVECTOR)pmf)(qw);
            break;
        }
        case 13: {
            RGBA rgbaRead;
            *(u32 *)&rgbaRead = pbis->ReadU32();
            FilterColorRgba8_1ed278(&rgbaRead);
            RGBA rgba = rgbaRead;
            (pbasicSet->*(PMFPV)pmf)(&rgba);
            break;
        }
        case 4: {
            VECTOR vec;
            vec.x = pbis->ReadFloat();
            vec.y = pbis->ReadFloat();
            vec.z = pbis->ReadFloat();
            MATRIX3Q mat;
            mat = LoadRotateMatrix(*(QW *)&vec);
            (pbasicSet->*(PMFPV)pmf)(&mat);
            break;
        }
        case 22: {
            CStackFrame frame;
            ARYS16 ary;
            int cElement = pbis->ReadU16();
            ary.c = cElement;
            ary.pv = PvAllocStackClear(cElement * 2);
            ReadBufferedStreamBytes(pbis, ary.c * 2, ary.pv);
            (pbasicSet->*(PMFPV)pmf)(&ary);
            break;
        }
        case 7:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 23:
            (pbasicSet->*pmf)(pbis->ReadS16());
            break;
        default:
            switch ((int)(peopid->otyp & ~0x8000) >> 12) {
            case 1:
                (pbasicSet->*pmf)(pbis->ReadU32());
                break;
            case 2:
                if (grfopt & 0x100) {
                    int oid = pbis->ReadS32();
                    OPTCALL *poptcall = (OPTCALL *)func_00210120(&B_003DD490);
                    poptcall->oid = oid;
                    poptcall->pmf = peopid->pmfSetAlt;
                    DCB *pdcb = func_001A5D58(plo);
                    pdcb->pfn = DcbCallOptionPlo;
                    pdcb->pv = poptcall;
                } else {
                    OPTCALL optcall;
                    optcall.oid = pbis->ReadS32();
                    optcall.pmf = peopid->pmfSet;
                    DcbCallOptionPlo(plo, &optcall);
                }
                break;
            }
            break;
        }
    }
}
