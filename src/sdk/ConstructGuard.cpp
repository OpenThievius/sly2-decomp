// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "globset.h"
struct SUB { int a; int b; int c; void *vptr; };
/* the words of a guard (STEPGUARD, 0x1010 bytes) that its constructor chain stores, vtable pointers included */
struct GUARDINIT { int f0; int f4; int f8; void *vptr; u8 unknown_0x10[0x70]; GLOBSET globset; u8 unknown_0xD0[0xA4]; int f174; u8 unknown_0x178[0xC38]; char jumper[0x70]; SUB sub; };
extern "C" char g_vtableSo[], D_002CB1F0[], g_vtableGuard[], g_vtableDirAnim[];
extern "C" int InitJumper(void *);

extern "C" GUARDINIT *ConstructGuard(GUARDINIT *pguard)
{
    void *vptrSub = D_002CB1F0;
    pguard->f0 = 0;
    pguard->f4 = 0;
    pguard->vptr = g_vtableSo;
    __7GLOBSET(&pguard->globset);
    pguard->f174 = 0;
    pguard->vptr = g_vtableGuard;
    InitJumper(pguard->jumper);
    SUB *psub = &pguard->sub;
    psub->vptr = vptrSub;
    pguard->sub.a = 0;
    pguard->sub.b = 0;
    psub->vptr = g_vtableDirAnim;
    return pguard;
}
