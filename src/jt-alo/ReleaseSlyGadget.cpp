#include "sly.h"
#include "clock.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" void SetClockRate(CLOCK *clocks, int index, float rate);
extern "C" void StopAmb(AMB *pamb, float fadeSeconds);
extern "C" void VirtualRefPtr_Assign(void *, void *);
extern "C" void func_00141E28(void *);
#ifdef __mips__
extern float g_3e1bec;
#else
#define g_3e1bec (*(float *)&g_sw.sTimeScale)
#endif

extern "C" void ReleaseSlyGadget(SLY *sly, int gadget)
{
    if (gadget == 0x1D || gadget == 0x2A) {
        SetClockRate(&g_2dded0, 1, 1.0f);
        void **slot = &sly->pemitter;
        if (*slot != 0) {
            StopAmb((AMB *)(*slot), 0.0f);
            VirtualRefPtr_Assign(slot, 0);
        }
        g_3e1bec = 0.0f;
    } else {
        func_00141E28(sly);
    }
}
