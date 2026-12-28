// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "dl.h"
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
int FFindDlEntry(DL *pdl, void *pv);
extern DL B_003DD08C;
void DeactivateAmb(AMB *pamb) {
    if (FFindDlEntry(&B_003DD08C, pamb) != 0) {
        RemoveDlEntry(&B_003DD08C, pamb);
        pamb->Release();
    }
}
}
