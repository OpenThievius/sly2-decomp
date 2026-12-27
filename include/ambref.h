/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Letting go of an ambient sound held through a reference pointer. C++ only. */
#ifndef SLY2_AMBREF_H
#define SLY2_AMBREF_H

extern "C" {
void StopAmb(void *pamb, float fadeSeconds);
void VirtualRefPtr_Assign(void **ppv, void *pv);
}

/* stops the sound, fading it out, and clears the reference */
static inline void ReleaseAmbRef(void **ppamb, float fadeSeconds)
{
    if (ppamb) {
        if (*ppamb) {
            StopAmb(*ppamb, fadeSeconds);
            VirtualRefPtr_Assign(ppamb, 0);
        }
    }
}

#endif
