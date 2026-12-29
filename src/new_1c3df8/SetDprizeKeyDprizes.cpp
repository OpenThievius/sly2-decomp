// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

struct AMB;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct AMB;
AMB *NewEmitter(s32 sfxid);
void RequestTaskState(void *, int, void *);
void SetDprizeDprizes(DPRIZE *, int);
}

// SetDprizeKeyDprizes: collecting the key asks its task for state 2
extern "C" void SetDprizeKeyDprizes(DPRIZEKEY *pkey, int dprizes)
{
    if (pkey->dprizes != dprizes) {
        if (dprizes == DPRIZES_COLLECTED) {
            void *pemitter = NewEmitter(0);
            SetEmitterUnpositioned((AMB *)pemitter, 0);
            if (pkey->ptask)
                RequestTaskState(pkey->ptask, 2, pkey);
            dprizes = DPRIZES_HIDDEN;
            pkey->HandleSpliceEvent(5, 0, 0, 0, 0);
        }
        SetDprizeDprizes(pkey, dprizes);
    }
}
