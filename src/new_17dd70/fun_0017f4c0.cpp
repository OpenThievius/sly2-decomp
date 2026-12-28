// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
struct SMA;
extern "C" void RetractSmaRef(SMA **ppsma);
struct ASEGA;
extern "C" void RetractAsegaHandle(ASEGA **ppasega);
struct ASEG;
extern "C" void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
struct SM;
extern "C" void func_001F1448(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
extern "C" void func_0017F4C0(SOHIT *psohit, ANIMENTRY *pentry)
{
    RetractSmaRef((SMA **)&psohit->hSma);
    RetractAsegaHandle((ASEGA **)&psohit->hAsega);
    if (pentry != 0) {
        ApplyAsegToHandle((ASEG *)pentry->aseg, (ALO *)psohit, 0.0f, 1.0f, pentry->flags, (ASEGA **)&psohit->hAsega);
        func_001F1448((SM *)pentry->sm, (ALO *)psohit, -1, pentry->flags, (SMA **)&psohit->hSma);
    }
}
