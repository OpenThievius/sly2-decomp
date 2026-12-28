// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
s32 FFindDlEntry(void *, void *);
extern char B_003DD08C;
void DeactivateAmb(AMB *pamb) {
    if (FFindDlEntry(&B_003DD08C, pamb) != 0) {
        RemoveDlEntry((DL *)&B_003DD08C, pamb);
        pamb->Release();
    }
}
}
