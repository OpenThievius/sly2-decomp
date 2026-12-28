#include "streamamb.h"
#include "sdk_api.h"
extern "C" void ApplyStreamAmbParams(STREAMAMB *pamb)
{
    unsigned grf = pamb->grf;
    if (grf & 0x70) {
        int grfParam = 0;
        int vol;
        int pitch;
        if (grf & 0x10) {
            grfParam = 1;
            vol = (int)(pamb->volAudible * 1024.0f);
        }
        if (grf & 0x20) grfParam |= 4;
        if (grf & 0x40) {
            grfParam |= 8;
            pitch = (int)(pamb->pitch * 12.0f);
        }
        func_00233088(SNDDRV_ID, 5, pamb->voice, grfParam, vol, pamb->pan, pitch);
    }
    if (pamb->grf & 0x180) {
        for (int slot = 0; slot < 6; slot++) {
            if (pamb->mask & (1 << slot))
                func_00233088(SNDDRV_ID, 6, pamb->voice, slot, (int)(pamb->vol[slot] * 1024.0f), pamb->slotPan[slot], 0);
        }
        pamb->mask = 0;
    }
}
