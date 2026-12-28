// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"
#include "pmfarg.h"
#ifdef __mips__
extern "C" void SetZapContinuation(JTZAP *zap, BYTES8 continuation)
{
    zap->continuation = continuation;
}
#else
// On a host the callback arrives as the address of its constant (PMFARG).
extern "C" void SetZapContinuation(JTZAP *zap, PMFARG continuation)
{
    zap->pcontinuation = (const PMF *)continuation;
}
#endif
