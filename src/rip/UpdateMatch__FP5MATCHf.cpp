// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "alo.h"
#include "ripkinds.h"

void LaunchMatch(MATCH *);
extern "C" {
void RemoveRip(RIP *);
}

/* Launches the effect once its start has come; at the end of its life its target takes its place in the world. */
void UpdateMatch(MATCH *effect, float dt)
{
    float now = g_2dded0.t;
    float start = effect->tStart;
    if (start <= now && effect->source != 0)
        LaunchMatch(effect);
    if (effect->dtLifetime < g_2dded0.t - effect->tStart) {
        effect->palo->Add();
        RemoveRip(effect);
    }
}
