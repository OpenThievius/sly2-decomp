/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cm.h"
#ifndef __mips__
#include <new> /* host: placement new */
#endif

/* The camera manager's constructor. On the PS2 it stores CM's vtable pointer (D_002CA4D0) itself and runs each policy member's init
   function; the last member is a CPLCY that is then given the vtable g_vtableCplookat. A host instead runs the real constructors by
   placement new. */
extern "C" {
struct CPLCY;
struct CPLCY *InitCplcy(struct CPLCY *policy);
CPLCYCAMOBJ *InitCplcyCamobj(CPLCYCAMOBJ *);
struct CPLOOK;
struct CPLOOK *InitCplook(struct CPLOOK *look);
struct CPLCY;
struct CPLCY *InitCpman(struct CPLCY *policy);
struct CPTN;
struct CPTN *InitCptn(struct CPTN *cptn);
struct K30CAM;
struct K30CAM *InitK30Cam(struct K30CAM *camera);
struct CPLCY;
struct CPLCY *func_00151208(struct CPLCY *policy);
struct CPLCY;
struct CPLCY *func_00151610(struct CPLCY *policy);
struct CPLCY;
struct CPLCY *func_001518C8(struct CPLCY *policy);
}
extern void *D_002CA4D0[];
extern void *g_vtableCplookat[];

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
    InitK30Cam(&pcm->k30cam);
    func_001518C8(&pcm->cpattach);
    InitCplcy(pcplcy);
    ((CPLCYVIEW *)pcplcy)->vtable = g_vtableCplookat;
    return pcm;
#else
    CM *pcmHost = new (pcm) CM;
    pcmHost->pframe = 0;
    pcmHost->psidebag = 0;
    return pcmHost;
#endif
}
