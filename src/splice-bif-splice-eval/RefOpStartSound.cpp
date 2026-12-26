#include "types.h"
#include "cref.h"

extern "C" {

CRef *ConstructScriptValueObject(CRef *, void *);
void *NewEmitter(s32);
void SetEmitterUnpositioned(void *, s32);

CRef *RefOpStartSound(CRef *arg0, s32 arg1, CRef *arg2) {
    s32 argument;
    void *emitter;

    argument = arg2[1].m_tag.m_n;
    emitter = NewEmitter(arg2->m_tag.m_n);
    SetEmitterUnpositioned(emitter, argument);
    ConstructScriptValueObject(arg0, emitter);
    return arg0;
}
}
