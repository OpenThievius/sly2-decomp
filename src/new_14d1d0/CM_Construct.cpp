/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cm.h"
#ifndef __mips__
#include <new> /* host: placement new */
#endif

/* The camera manager's constructor. On the PS2 it stores CM's vtable pointer itself (retail's table D_002CA4D0, through BASICVIEW, since
   gcc 2.95's class has no such field to name) and each policy member is initialised by its class's init function; the last one is a CPLCY
   whose vtable becomes D_002CD378 (ActivateCplookat). On a host the compiler lays CM out (the vptr first, 8-byte pointers), so the policy
   members and the vtable come from the real classes: placement new runs every member's constructor, the init functions are not called. */
extern "C" {
CPLCY *InitCplcy(CPLCY *);
CPLCYCAMOBJ *InitCplcyCamobj(CPLCYCAMOBJ *);
CPLOOK *InitCplook(CPLOOK *);
CPLCY *InitCpman(CPLCY *);
CPTN *InitCptn(CPTN *);
K30CAM *func_00150728(K30CAM *);
CPCLOSE *func_00151208(CPCLOSE *);
CPPOLICY *func_00151610(CPPOLICY *);
CPLCY *func_001518C8(CPLCY *);
}
extern void *D_002CA4D0[];
extern void *D_002CD378[];

extern "C" CM *CM_Construct(CM *pcm) {
#ifdef __mips__
    CPLCY *pcplcy;

    pcm->pframe = 0;
    pcplcy = &pcm->cplookat;
    pcm->psidebag = 0;
    ((BASICVIEW *)pcm)->vtable = D_002CA4D0;
    InitCpman(&pcm->cpman);
    InitCptn(&pcm->cptn);
    InitCplook(&pcm->cplook);
    InitCplcyCamobj(&pcm->cplcyCamobj);
    func_00151208(&pcm->cpclose);
    func_00151610(&pcm->cppolicy);
    func_00150728(&pcm->k30cam);
    func_001518C8(&pcm->cpattach);
    InitCplcy(pcplcy);
    ((CPLCYVIEW *)pcplcy)->vtable = D_002CD378;
    return pcm;
#else
    CM *pcmHost = new (pcm) CM;
    pcmHost->pframe = 0;
    pcmHost->psidebag = 0;
    return pcmHost;
#endif
}
