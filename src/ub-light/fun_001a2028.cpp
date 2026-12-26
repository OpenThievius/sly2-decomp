// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"
#include "pmfarg.h"
extern "C" {
s32 NewEmitter(int);
void SetEmitterUnpositioned(s32, int);
void SetJtZapState(JTZAP *, s32);
void SetZapContinuation(JTZAP *, PMFARG);
extern PMFCONSTANT D_002A6790;
void func_001A2028(JTZAP *pzap) {
    SetEmitterUnpositioned(NewEmitter(0x6A), 0);
    SetJtZapState(pzap, 6);
    SetZapContinuation(pzap, PMF_ARG(D_002A6790, D_002A6790.value));
}
}
