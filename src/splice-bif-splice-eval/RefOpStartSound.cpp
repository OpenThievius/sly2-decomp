#include "types.h"

struct CRef;
extern "C" {
struct RefCell { s32 tag; s32 value; s32 field_0x8; s32 field_0xC; };

CRef *ConstructScriptValueObject(CRef *, void *);
void *NewEmitter(s32);
void SetEmitterUnpositioned(void *, s32);

CRef *RefOpStartSound(CRef *arg0, s32 arg1, RefCell *arg2) {
    s32 argument;
    void *emitter;

    argument = arg2->field_0xC;
    emitter = NewEmitter(arg2->value);
    SetEmitterUnpositioned(emitter, argument);
    ConstructScriptValueObject(arg0, emitter);
    return arg0;
}
}
