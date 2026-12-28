#include "sly2.h"
#include "so.h"
#include "pmfarg.h"
#include "oxa.h"
extern "C" char B_003DD490[];
extern PMFCONSTANT D_002A8278;
extern "C" void QueueSwCallbackOnce(char *, SO *, PMFARG, int);
#define PM PMF_ARG(D_002A8278, D_002A8278.value)

extern "C" void func_001F4F10(SO *pso)
{
    OXA *poxa = pso->poxa;
    if (poxa->pcontact != 0) {
        QueueSwCallbackOnce(B_003DD490, pso, PM, 0);
    } else if ((pso->grfso & 0x3000000UL) != 0) {
        for (OX *link = poxa->first; link != 0; link = link->next) {
            if (link->pxp != 0) {
                QueueSwCallbackOnce(B_003DD490, pso, PM, 0);
                break;
            }
        }
    }
}
