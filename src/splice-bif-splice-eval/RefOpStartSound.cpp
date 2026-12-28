#include "types.h"
#include "cref.h"

struct AMB;
struct LO;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {

AMB *NewEmitter(s32 sfxid);
CRef *ConstructScriptValueObject(CRef *, void *);

CRef *RefOpStartSound(CRef *pref, int carg, CRef *aref) {
    LO *palo = (LO *)aref[1].m_tag.m_pbasic;
    AMB *pamb = NewEmitter(aref[0].m_tag.m_n);
    SetEmitterUnpositioned(pamb, palo);
    ConstructScriptValueObject(pref, pamb);
    return pref;
}
}
