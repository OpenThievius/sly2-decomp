/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The reference cell, 8 bytes: the declared copy constructor makes it a BLKmode aggregate in g++ 2.95 (a 16-byte stack slot,
   returned through memory) as in retail (docs/contributing/exceptions.md "Frames"). */
struct CRef_124690 { int tag; int value; CRef_124690() {} CRef_124690(const CRef_124690 &); };
struct BASIC_124690;
extern "C" CRef_124690 *CopyScriptValue(CRef_124690 *, CRef_124690 *);
extern "C" void CRef_Destruct(CRef_124690 *);
extern "C" CRef_124690 *SetScriptValueObject(CRef_124690 *, BASIC_124690 *);
extern BASIC_124690 B_003DD040;
extern "C" CRef_124690 *func_00124690(CRef_124690 *presult) {
    CRef_124690 ref;
    ref.tag = -1;
    SetScriptValueObject(&ref, &B_003DD040);
    CopyScriptValue(presult, &ref);
    CRef_Destruct(&ref);
    return presult;
}
