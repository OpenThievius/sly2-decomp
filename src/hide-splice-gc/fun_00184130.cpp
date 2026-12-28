#include "types.h"
#include "lo.h"
#include "pzo_hide.h"
/* an attach point as the LO it is: its fields are ATTACHPT's */
struct OBJ : LO {
};
extern char g_sw[], g_jobmgr[];
extern "C" void TriggerRsmg(void *, int, RSMG *, void *, int);
extern "C" void ApplyTaskStateRequests(void *, int, void *, void *);
extern "C" void StartJsg(int, int);

extern "C" void func_00184130(OBJ *self, int ploGrab)
{
    ATTACHPT *pattach = (ATTACHPT *)self;
    pattach->ploGrab = (void *)ploGrab;
    self->PostMessage(6, self);
    TriggerRsmg(g_sw, pattach->crsmg, pattach->arsmg, self, 1);
    ApplyTaskStateRequests(g_jobmgr, pattach->ctaskreq, pattach->ataskreq, self);
    self->HandleSpliceEvent(5, 0, 0, 0, 0);
    if (pattach->jsg)
        StartJsg(pattach->jsg, ploGrab);
}
