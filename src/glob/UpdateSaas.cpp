#include "sw.h"
#include "sly2.h"
#include "saa.h"
extern SW B_003DD490;
extern "C" {
int FUpdatableSaa__FP3SAA(SAA *);
void UpdateSaas(void)
{
    char frame[0x10] __attribute__((aligned(16))); // retail frame shows a dead 0x10 area
    SAA *saa = ((SAA *)B_003DD490.slSaa.pvFirst);
    while (saa && saa->owner == 0) {
        if (FUpdatableSaa__FP3SAA(saa) != 0) saa->Update();
        saa = saa->next;
    }
}
}
