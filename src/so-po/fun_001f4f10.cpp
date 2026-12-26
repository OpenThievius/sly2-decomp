#include "sly2.h"
#include "so.h"
#include "pmfarg.h"
#include "oxa.h"
#include "pmf8.h"
extern "C" char B_003DD490[];
extern PMF8 D_002A8278;
extern "C" void QueueSwCallbackOnce(char *, SO *, PMFARG, int);
#define PM PMF_ARG(D_002A8278, D_002A8278.value)

void func_001F4F10(SO *so)
{
    OXA *oxa = so->poxa;
    if (oxa->pcontact != 0) {
        QueueSwCallbackOnce(B_003DD490, so, PM, 0);
    } else if ((so->grfso & 0x3000000UL) != 0) {
        for (OX *link = oxa->first; link != 0; link = link->next) {
            if (link->pxp != 0) {
                QueueSwCallbackOnce(B_003DD490, so, PM, 0);
                break;
            }
        }
    }
}
