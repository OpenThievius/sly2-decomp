#include "ee.h"
#include "interrupts.h"

int StopDmaChannel(volatile unsigned int *channelControl)  // volatile-ok: pointer to a DMA channel control register (register block)
{
    int interruptsWereEnabled;
    unsigned int enabler;
    unsigned int old;

    interruptsWereEnabled = DIntr();
    enabler = EE_REGISTER(volatile unsigned int, 0x1000F520);
    if (!(enabler & 0x10000)) {
        EE_REGISTER(volatile unsigned int, 0x1000F590) = enabler | 0x10000;
    }
    (void)EE_REGISTER(volatile unsigned int, 0x1000E000);
    old = *channelControl;
    *channelControl = old & 0xFFFFFEFF;
    EE_REGISTER(volatile unsigned int, 0x1000F590) = enabler;
    if (interruptsWereEnabled) {
        EIntr();
    }
    return old;
}
