#include "sly.h"
#include "clock.h"
struct CPDEFI;
extern "C" void GetJtCpdefi(JT *pjt, CPDEFI *pcpdefi);
extern "C" void GetJtPipeCpdefi(void *, int *);

extern "C" void GetSlyCpdefi(SLY *psly, int *cpdefi)
{
    if (psly->jts != 0 && psly->jts != 0x12 && psly->field_0x4CC != 0 && psly->field_0xF54 != 1)
        psly->field_0x1AA4 = g_2dded0.t;
    GetJtCpdefi(psly, (CPDEFI *)cpdefi);
    switch (psly->jts) {
    case 8:
        GetJtPipeCpdefi(&psly->field_0xF50, cpdefi);
        break;
    case 3: case 5: case 6:
        *cpdefi |= 1;
        break;
    }
}
