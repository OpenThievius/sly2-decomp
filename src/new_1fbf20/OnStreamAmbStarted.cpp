#include "streamamb.h"
struct AMB;
extern "C" void SetAmbGrf(AMB *pamb, s32 grfMask, s32 grfValue);
struct AMB;
extern "C" void ContinueAmb(AMB *pamb);
extern "C" void OnStreamAmbStarted(int voice, s64 handle)
{
    STREAMAMB *amb = (STREAMAMB *)handle;
    amb->voice = voice;
    if (voice) {
        SetAmbGrf(amb, 0x1000, 0x1000);
    } else {
        ContinueAmb(amb);
        amb->fPending = 0;
        if (!(amb->grf & 8))
            amb->Slot7();
    }
    amb->Release();
}
