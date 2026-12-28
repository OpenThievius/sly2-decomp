#include "rtalo.h"
#include "sly2.h"
extern "C" void func_001BED18(RTALO *alo)
{
    ROGWINDOW *pwindow = alo->pwindow;
    if (pwindow) {
        pwindow->pcamobj = 0;
        alo->pwindow = 0;
        for (int ipso = 0; ipso < alo->count; ipso++) {
            SO *pso = alo->apso[ipso];
            if (alo->aflag[ipso] & 1)
                pso->Remove();
            if (alo->aflag[ipso] & 2)
                pso->Slot21(1);
        }
        alo->Slot21(0);
        alo->HandleSpliceEvent(3, 0, 0, 0, 0);
    }
}
