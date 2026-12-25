/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"
#include "clock.h"

/* Rescales the effect's life and start so that it ends within `limit` seconds, at the same fraction of its life as now. */
void ForceRipFade__FP3RIPf(struct RIP *effect, float limit) {
    float lifetime = effect->dtLifetime;
    float remaining = lifetime - (g_2dded0.t - effect->tStart);
    if (limit < remaining) {
        float remainingFraction = remaining / lifetime;
        float newLifetime = limit / remainingFraction;
        effect->dtLifetime = newLifetime;
        effect->tStart = g_2dded0.t - ((1.0f - remainingFraction) * newLifetime);
    }
}
