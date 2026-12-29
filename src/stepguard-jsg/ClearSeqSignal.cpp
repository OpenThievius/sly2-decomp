// SPDX-License-Identifier: GPL-3.0-or-later
#include "jsg.h"
void *memmove(void *, const void *, unsigned int);
extern "C" void ClearSeqSignal(JSG *pjsg, int signal)
{
    for (int index = 0; index < pjsg->csignal; index++) {
        s32 *psignal = &pjsg->asignal[index];
        s32 *psignalNext = psignal + 1;
        if (*psignal == signal) {
            memmove(psignal, psignalNext, (pjsg->csignal - index) * sizeof(s32) - sizeof(s32));
            pjsg->csignal -= 1;
            return;
        }
    }
}
