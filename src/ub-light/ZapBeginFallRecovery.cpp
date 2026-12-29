// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"
#include "pmfarg.h"
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct AMB;
struct LO;
void SetJtZapState(JTZAP *, s32);
void SetZapContinuation(JTZAP *, PMFARG);
extern PMFCONSTANT D_002A6790;
void ZapBeginFallRecovery(JTZAP *pzap) {
    SetEmitterUnpositioned(NewEmitter(0x6A), 0);
    SetJtZapState(pzap, 6);
    SetZapContinuation(pzap, PMF_ARG(D_002A6790, D_002A6790.value));
}
}
