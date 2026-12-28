#include "sly2.h"
#include "sw.h"
#include "button.h"
#include "asega.h"
/* the BTN's two segment lists as an array: on, off */
struct BTNASH {
    BUTTON *pbutton;
    ASHLIST aash[2];
};
enum SEEK { SEEK_X };
extern char g_jobmgr[];
extern "C" {
extern SW g_sw;
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct ASEGA *PasegaEnsureAseg__FP4ASEGP3ALO4SEEKffi(ASEG *, void *, SEEK, float, float, int);
void TriggerRsmg(void *, int, void *, void *, int);
extern "C" void StartJsg(struct JSG *pjsg, struct LO *ploSubject);
struct TASKSTATEREQUEST;
void ApplyTaskStateRequests(void *unused, s32 crequest, struct TASKSTATEREQUEST *arequest, struct LO *ploContext);
}
/* plays the segments of the button's on list (iash 0) or off list (iash 1), each on the object it names */
extern "C" void RunBtnAsegs(BTN *pbtn, int iash)
{
    BTNASH *pbtnash = (BTNASH *)pbtn;
    for (int ientry = 0; ientry < (s32)pbtnash->aash[iash].count; ientry++) {
        ASEG *paseg = (ASEG *)pbtnash->aash[iash].aentry[ientry].plo;
        if (paseg != 0) {
            int oid = ((ROOT *)paseg->prootEntry)->plo->oid;
            int grfapl = pbtnash->aash[iash].aentry[ientry].nArg;
            void *ploTarget;
            if (pbtn->pbutton->oid == oid)
                ploTarget = pbtn->pbutton;
            else if (oid != -1)
                ploTarget = PloFindSwObject_thunk(&g_sw, 4, oid, pbtn->pbutton);
            else
                ploTarget = 0;
            if (pbtn->fSeekEnd != 0) {
                int seek = 0;
                if (pbtn->svtAsegs < 0.0f)
                    seek = 2;
                PasegaEnsureAseg__FP4ASEGP3ALO4SEEKffi(paseg, ploTarget, (SEEK)seek, 0.0f, pbtn->svtAsegs, grfapl);
            } else {
                PasegaEnsureAseg__FP4ASEGP3ALO4SEEKffi(paseg, ploTarget, (SEEK)1, 0.0f, pbtn->svtAsegs, grfapl);
            }
        }
    }
    TriggerRsmg(&g_sw, pbtn->crsmg, pbtn->arsmg, pbtn->pbutton, iash == 0);
    if (iash == 0) {
        if (pbtn->pjsg != 0)
            StartJsg((struct JSG *)pbtn->pjsg, pbtn->pjsgSubject);
        ApplyTaskStateRequests(g_jobmgr, pbtn->ctaskreq, (TASKSTATEREQUEST *)pbtn->ataskreq, pbtn->pbutton);
    }
}
