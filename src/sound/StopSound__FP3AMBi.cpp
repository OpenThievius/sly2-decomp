// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
/* the sound driver's ticks in a second */
static const float SOUND_TICKS_PER_SECOND = 240.0f;

extern "C" {
void snd_AutoVol(s32 voice, s32 volume, s32 ticks, s32 mode);
void snd_StopSound(s32 voice);
void StopSound__FP3AMBi(AMB *pamb)
{
    f32 fadeSeconds = pamb->fadeSeconds;
    if (fadeSeconds > 0.0f) {
        snd_AutoVol(pamb->voice, -4, (s32)(fadeSeconds * SOUND_TICKS_PER_SECOND), 2);
        return;
    }
    snd_StopSound(pamb->voice);
}
}
