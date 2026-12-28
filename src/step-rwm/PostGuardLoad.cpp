// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pmfarg.h"
#include "stepguard.h"
struct SOPROPERTY;
/* The routine PostGuardLoad creates (class 0x71): its home follows LO's fields. */
struct ROUTINE : LO { HOME *phome; };
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
struct STEP;
void PostStepLoad(STEP *pstep);
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
struct STEP;
void SetStepGravityRatio__FP4STEPf(STEP *step, float ratio);
void BindGuardAnimrefs(STEPGUARD *);
void ResolveGuardAimObjects(STEPGUARD *);
extern "C" void *__builtin_new(unsigned int);
void func_0020CE28(void *, STEPGUARD *);
struct GUARDDAMAGE;
void func_0020D1B0(GUARDDAMAGE *pdamage, STEPGUARD *pguard);
void QueueSwCallback(void *, STEPGUARD *, PMFARG, int);
LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
struct SCRIPT;
void AddScriptGoto(f32 field_0x14, SCRIPT *pscript, int oid, int field_0x10);
struct XF;
struct SO;
XF *func_001F4C58(SO *pso, int oid, int dof);
void *func_0012DC18(STEPGUARD *, void *, int, int, int, QW);
extern SOPROPERTY D_002C3CF8[];
extern char B_003DD490[];
extern const PMFCONSTANT D_002A8608;
extern QW RO_002A2DE0;
}
extern "C" void PostGuardLoad(STEPGUARD *guard)
{
    PostStepLoad(guard);
    SetSoProperties(guard, 1, D_002C3CF8);
    SetStepGravityRatio__FP4STEPf(guard, guard->field_0x260);
    SetXfKind(guard, guard->pxfLinear, 2);
    SetXfKind(guard, guard->pxfAngular, 2);
    BindGuardAnimrefs(guard);
    ResolveGuardAimObjects(guard);
    FALLCHECK *pfallcheck = (FALLCHECK *)__builtin_new(sizeof(FALLCHECK));
    guard->pfallcheck = pfallcheck;
    func_0020CE28(pfallcheck, guard);
    GUARDDAMAGE *pdamage = (GUARDDAMAGE *)__builtin_new(sizeof(GUARDDAMAGE));
    guard->pdamage = pdamage;
    func_0020D1B0(pdamage, guard);
    if (guard->pscope->field_0x24 == 0)
        QueueSwCallback(B_003DD490, guard, PMF_ARG(D_002A8608, D_002A8608.value), 0);
    ROUTINE *routine = (ROUTINE *)PloNew(0x71, 0, 0x2CB, -1);
    guard->field_0x2EC = routine;
    AddScriptGoto(40.0f, (SCRIPT *)routine, -1, -1);
    ROUTINE *created = (ROUTINE *)guard->field_0x2EC;
    guard->phome = created->phome;
    created->Remove();
    if (guard->field_0x3F4) {
        guard->field_0x3F4->Remove();
    }
    if (guard->field_0x3F8) {
        guard->field_0x3F8->Remove();
    }
    void *found = func_001F4C58(guard, guard->oid, 0xC);
    if (found)
        guard->field_0xFC4 = func_0012DC18(guard, found, 0, 7, 2, RO_002A2DE0);
}
