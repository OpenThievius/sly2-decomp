/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The reference cell, 8 bytes: the declared copy constructor makes it a BLKmode aggregate in g++ 2.95 (a 16-byte stack slot,
   returned through memory) as in retail (docs/contributing/exceptions.md "Frames"). */
struct CRef_1246E0 { int tag; int value; CRef_1246E0() {} CRef_1246E0(const CRef_1246E0 &); };
struct BASIC_1246E0;
extern "C" CRef_1246E0 *CopyScriptValue(CRef_1246E0 *, CRef_1246E0 *);
extern "C" void CRef_Destruct(CRef_1246E0 *);
extern "C" CRef_1246E0 *SetScriptValueObject(CRef_1246E0 *, BASIC_1246E0 *);
extern BASIC_1246E0 B_002DDF40;
extern "C" CRef_1246E0 *RefOpFindCameraObject(CRef_1246E0 *presult) {
    CRef_1246E0 ref;
    ref.tag = -1;
    SetScriptValueObject(&ref, &B_002DDF40);
    CopyScriptValue(presult, &ref);
    CRef_Destruct(&ref);
    return presult;
}
