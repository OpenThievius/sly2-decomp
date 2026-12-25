// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "lo.h"

/* a delayed effect: rip.h's RIP and its own words from 0xF0 (LaunchMatch) */
struct MATCH {
    u8 unknown_0x0[0x14];
    /* 0x14 */ float start;
    /* 0x18 */ float lifetime;
    /* 0x1C */ LO *target;
    u8 unknown_0x20[0xE4];
    /* 0x104 */ int source; /* the object whose pose it takes when it starts, 0 once it has */
};
struct RIP;
void LaunchMatch(MATCH *);
extern "C" {
void RemoveRip(RIP *);
}

/* Launches the effect once its start has come; at the end of its life its target takes its place in the world. */
void UpdateMatch(MATCH *effect, float dt)
{
    float now = g_2dded0.t;
    float start = effect->start;
    if (start <= now && effect->source != 0)
        LaunchMatch(effect);
    if (effect->lifetime < g_2dded0.t - effect->start) {
        effect->target->Add();
        RemoveRip((RIP *)effect);
    }
}
