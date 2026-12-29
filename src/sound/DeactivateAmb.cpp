// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "dl.h"
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
int FFindDlEntry(DL *pdl, void *pv);
extern DL g_dlAmbActive;
void DeactivateAmb(AMB *pamb) {
    if (FFindDlEntry(&g_dlAmbActive, pamb) != 0) {
        RemoveDlEntry(&g_dlAmbActive, pamb);
        pamb->Release();
    }
}
}
