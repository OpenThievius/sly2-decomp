#include "cref.h"
extern "C" {

void *CopyScriptValue(s32, void *);
void CRef_Destruct(void *);
void SetGadgetAcquired(s32, s32);
void SetTag__4CRef4TAGK(void *, s32);

s32 RefOpSetPukAcquired(s32 arg0, s32 arg1, CRef *arg2) {
    char sp[0x10];
    SetTag__4CRef4TAGK(sp, 0x24);
    SetGadgetAcquired(arg2[0].m_tag.m_n, arg2[1].m_tag.m_n);
    CopyScriptValue(arg0, sp);
    CRef_Destruct(sp);
    return arg0;
}
}
