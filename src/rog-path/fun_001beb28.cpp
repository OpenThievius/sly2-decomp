#include "rtalo.h"
#include "sw.h"
#include "sly2.h"
#include "grfentry.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
#ifdef __mips__
extern ROGWINDOW B_003E1A78[];
#else
#define B_003E1A78 (B_003DD490.arogwindow)
#endif
#ifdef __mips__
extern char B_003DD4BC[];
#else
#define B_003DD4BC ((char *)&B_003DD490.dlRootNext)
#endif
struct LO;
s32 FIsLoInWorld(LO *lo);
}
extern "C" ROGWINDOW *func_001BEB28(RTALO *alo)
{
    if (alo->pwindow == 0) {
        for (unsigned iwindow = 0; iwindow < 2; iwindow++) {
            ROGWINDOW *pwindow = &B_003E1A78[iwindow];
            if (pwindow->pcamobj == 0) {
                alo->pwindow = pwindow;
                break;
            }
        }
        if (alo->pwindow != 0) {
            alo->pwindow->pcamobj = alo;
            for (int ipso = 0; ipso < alo->count; ipso++) {
                u32 *pflag = &alo->aflag[ipso];
                SO *pso = alo->apso[ipso];
                *pflag = 0;
                if (((pso->grfo >> 60) & 1) == 0) {
                    *pflag = 1;
                    pso->Add();
                    if (FIsLoInWorld(pso) == 0) {
                        AppendDlEntry((DL *)B_003DD4BC, (void *)pso->proot);
                        ((ROOT *)pso->prootEntry)->plo->Slot23();
                    }
                }
                u32 grfSw = pso->grfSw;
                if (!(grfSw & 1))
                    grfSw = pso->pgrfentry->grf;
                if (grfSw & 8) {
                    *pflag |= 2;
                    pso->Slot21(0);
                }
            }
            alo->Slot21(1);
            alo->HandleSpliceEvent(2, 0, 0, 0, 0);
        }
    }
    return alo->pwindow;
}
