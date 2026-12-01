// SPDX-License-Identifier: GPL-3.0-or-later
// Unaligned 8-byte store (ldl/ldr, sdl/sdr): a by-value struct of bytes.
#include "jtzap.h"
#include "pmfarg.h"
#ifdef __mips__
void SetZapContinuation(JTZAP *zap, BYTES8 continuation)
{
    zap->continuation = continuation;
}
#else
// On a host the callback arrives as the address of its constant (PMFARG).
void SetZapContinuation(JTZAP *zap, PMFARG continuation)
{
    zap->pcontinuation = (const PMF *)continuation;
}
#endif
