// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
int FFindDlEntry(DL *, void *);
extern DL g_dlAmbActive;

void ActivateAmb(AMB *pamb)
{
    if (FFindDlEntry(&g_dlAmbActive, pamb) == 0) {
        pamb->AddRef();
        AppendDlEntry(&g_dlAmbActive, pamb);
    }
}
}
