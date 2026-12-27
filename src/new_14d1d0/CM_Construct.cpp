/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cm.h"
#ifndef __mips__
#include <new> /* host: placement new */
#endif

/* The camera manager's constructor. On the PS2 it stores CM's vtable pointer (D_002CA4D0) itself and runs each policy member's init
   function; the last member is a CPLCY that is then given the vtable D_002CD378. A host instead runs the real constructors by
   placement new. */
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
    pcm->pframe = 0;
    CPLCY *pcplcy = &pcm->cplookat;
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
