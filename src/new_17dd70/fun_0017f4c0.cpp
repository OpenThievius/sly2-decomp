// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
extern "C" void RetractSmaRef(int *);
extern "C" void RetractAsegaHandle(int *);
extern "C" void ApplyAsegToHandle(float, float, void *, SO *, unsigned, int *);
extern "C" void func_001F1448(void *, SO *, int, unsigned, int *);
void func_0017F4C0(SOHIT *psohit, ANIMENTRY *pentry)
{
    RetractSmaRef(&psohit->hSma);
    RetractAsegaHandle(&psohit->hAsega);
    if (pentry != 0) {
        ApplyAsegToHandle(0.0f, 1.0f, pentry->aseg, psohit, pentry->flags, &psohit->hAsega);
        func_001F1448(pentry->sm, psohit, -1, pentry->flags, &psohit->hSma);
    }
}
