#include "rtalo.h"
#include "sw.h"
#include "sly2.h"
#include "grfentry.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
#ifdef __mips__
extern ROGWINDOW g_sw_arogwindow[];
#else
#define g_sw_arogwindow (g_sw.arogwindow)
#endif
#ifdef __mips__
extern char g_sw_dlRootNext[];
#else
#define g_sw_dlRootNext ((char *)&g_sw.dlRootNext)
#endif
struct LO;
s32 FIsLoInWorld(LO *lo);
}
extern "C" ROGWINDOW *RtAlo_Show(RTALO *alo)
{
    if (alo->pwindow == 0) {
        for (unsigned iwindow = 0; iwindow < 2; iwindow++) {
            ROGWINDOW *pwindow = &g_sw_arogwindow[iwindow];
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
                        AppendDlEntry((DL *)g_sw_dlRootNext, (void *)pso->proot);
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
