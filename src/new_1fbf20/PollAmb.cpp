#include "amb.h"
extern "C" {
void SetAmbGrf(AMB *pamb, s32 grfMask, s32 grfValue);
void snd_SoundIsStillPlaying_CB(s32, void *, void *);
extern char OnAmbVoicePolled;
void PollAmb(AMB *pamb) {
    if (pamb->grf & 0x400) {
        pamb->AddRef();
        snd_SoundIsStillPlaying_CB(pamb->voice, &OnAmbVoicePolled, pamb);
        SetAmbGrf(pamb, 0x400, 0);
    }
}
}
