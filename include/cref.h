/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CRef, a value of the Splice script language: a tag and a payload, 8 bytes.

   Names from the Sly 1 decompilation (source: sly1 include/splice/ref.h, CC0; THIRD_PARTY_NOTICES.md). The size is Sly 2's
   own: func_001239D8 reads aref[1].m_tag at 0xC, so an array of CRef steps by 8.

   Sly 2's tags are not Sly 1's values: each one below is the constant that Sly 2's setter of that kind writes (SetScriptValueInt
   0x15, CRef_SetF32 0x16, SetScriptValueBool 0x17, SetScriptValueSymbol 0x18, SetScriptValueBuiltin 0x19, SetScriptValueVectorByValue 0x1A, SetScriptValueMatrix
   0x1B, SetScriptValueQuadratic 0x1C, SetScriptValuePair 0x1D, SetScriptValueTriple 0x1E, ConstructScriptValueChain 0x1F, SetScriptValueFunction 0x20,
   SetScriptValueObject 0x21, SetScriptValueHostFunction 0x22). 0x24 is what the bindings of functions with no result return (Void); 0x23 is a
   kind CRef's operator== knows but no setter names yet. C and C++. */
#ifndef SLY2_CREF_H
#define SLY2_CREF_H
#include "sly2.h"
#include "asmlabel.h"

enum TAGK {
    TAGK_Nil = -1, /* no value: DivideScriptValues and the RefOp functions set a result's tag to -1 (addiu -1) before filling it */
    TAGK_S32 = 0x15,
    TAGK_F32 = 0x16,
    TAGK_Bool = 0x17,
    TAGK_Symid = 0x18,
    TAGK_Bifk = 0x19,
    TAGK_Vector = 0x1A,
    TAGK_Matrix = 0x1B,
    TAGK_Clq = 0x1C,
    TAGK_Lm = 0x1D,
    TAGK_Smp = 0x1E,
    TAGK_Pair = 0x1F,
    TAGK_Proc = 0x20,
    TAGK_Basic = 0x21,
    TAGK_Method = 0x22,
    TAGK_Void = 0x24
};

struct CPair;
struct CProc;
struct CLQ;
struct LM;
struct SMP;
struct BASIC;
struct CMethod;

union TAG {
    s32 m_n;
    f32 m_g;
    s32 m_bool;
    u32 m_symid;
    s32 m_bifk;
    struct CPair *m_ppair;
    struct CProc *m_pproc;
    struct VECTOR *m_pvector;
    struct MATRIX4 *m_pmatrix;
    struct CLQ *m_pclq;
    struct LM *m_plm;
    struct SMP *m_psmp;
    struct BASIC *m_pbasic;
    struct CMethod *m_pmethod;
};

#ifdef __cplusplus
/* The special members as the Splice bindings use them: a default constructor that does nothing (no call), an
   out-of-line copy constructor (0x1291A8: copies the two words and calls Incref) used to return a CRef by value, and an inline
   destructor that calls Decref (0x129EC8) with `this` alone; an out-of-line destructor would also pass g++'s in-charge flag,
   which these calls lack. CRef(n, tagk) is inline and builds a value in place, tag stored first but the value
   argument first in the list. */
struct CRef {
    TAGK m_tagk;
    TAG m_tag;
    CRef() {}
    CRef(int n, TAGK tagk) { m_tagk = tagk; m_tag.m_n = n; }
    explicit CRef(TAGK tagk) { SetTag(tagk); } /* a value with no payload: nil, void, the empty list */
    /* a value of each kind held by pointer; a source that builds one defines it inline over its ConstructScriptValue function */
    explicit CRef(struct VECTOR *pvector);
    explicit CRef(struct MATRIX4 *pmatrix);
    explicit CRef(struct CLQ *pclq);
    explicit CRef(struct LM *plm);
    explicit CRef(struct SMP *psmp);
    explicit CRef(struct CPair *ppair);
    explicit CRef(struct CProc *pproc);
    explicit CRef(struct BASIC *pbasic);
    CRef(const CRef &ref) SLY2_ASM_LABEL("CopyScriptValue");
    ~CRef() { Decref(); }
    CRef &operator=(const CRef &ref) SLY2_ASM_LABEL("__as__4CRefRC4CRef");
    int operator==(const CRef &ref);
    void Incref() SLY2_ASM_LABEL("CRef_AddRef");   /* the labels name the definitions (CRef_AddRef, CRef_Destruct, __as__4CRefRC4CRef): */
    void Decref() SLY2_ASM_LABEL("CRef_Destruct"); /* a member call and a call by name reach one symbol on any build (include/asmlabel.h) */
    void SetTag(TAGK tagk);
    /* the setters return this (SetScriptValueInt, SetScriptValueBool, SetScriptValueObject end with it) */
    CRef &SetS32(int n);
    CRef &SetBool(int fBool);
    CRef &SetF32(f32 g);                /* SetF32__4CReff (0x129558): bindings that return a float (0x101B60, 0x104AF0, 0x102538, 0x1021D0) */
    CRef &SetBasic(struct BASIC *pbasic);
};
#else
struct CRef {
    enum TAGK m_tagk;
    union TAG m_tag;
};
#endif
typedef struct CRef CRef;

#if defined(__mips__)
typedef char check_CRef_size[(sizeof(struct CRef) == 8) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct CFrame;
struct MATRIX;

extern "C" {
CRef *RefOpSetCarOrCdr(CRef *pref, int carg, CRef *aref, CFrame *pframe, int tagkSet);
}

CRef *SetScriptValueMatrix(CRef *self, MATRIX *matrix);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct MATRIX4;

extern "C" {
CRef CRef_RefCoerceS32(CRef *pref);
CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure);
CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix);
CRef *SetScriptValueSymbol(CRef *self, int symbolId);
}
#endif

#endif
