#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "saa.h"
extern SW B_003DD490;
extern "C" {
int FUpdatableSaa__FP3SAA(SAA *);
void UpdateSaas(void)
{
    CListWalk walk(&B_003DD490.slSaa);
    SAA *saa = ((SAA *)B_003DD490.slSaa.pvFirst);
    while (saa && saa->owner == 0) {
        if (FUpdatableSaa__FP3SAA(saa) != 0) saa->Update();
        saa = saa->next;
    }
}
}
