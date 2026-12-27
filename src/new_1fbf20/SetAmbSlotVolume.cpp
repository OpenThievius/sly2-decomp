#include "sly2.h"
#include "streamamb.h"
#include "lm.h"
extern LM g_2bbb60;
float GLimitLm(LM *, float);
extern "C" void SetAmbGrf(AMB *, int, int);
extern "C" void SetAmbSlotVolume(STREAMAMB *amb, unsigned slot, float vol)
{
    if (slot < 6) {
        float limited = GLimitLm(&g_2bbb60, vol);
        int volOld = (int)(amb->vol[slot] * 1024.0f);
        int volNew = (int)(limited * 1024.0f);
        if (volNew != volOld) {
            amb->mask |= 1 << slot;
            amb->vol[slot] = limited;
            SetAmbGrf(amb, 0x80, 0x80);
        }
    }
}
