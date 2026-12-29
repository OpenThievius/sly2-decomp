// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "clock.h"
#include "fbsprite.h"
#define HUDBLOT_COUNT 4

struct SMPA20F7E0;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int IsBlotMovieDrawn(BLOT *blot);
float ApproachValueClampingVelocity(float, float, float, float, SMPA20F7E0 *, float *);
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct AMB;
struct LO;
extern char D_002C3E88;
extern float D_002C3E80;
static inline float ClampLow(float value, float low) { return value < low ? low : value; }
void UpdateSwHudBlots(SW *psw)
{
    float level = 0.0f;
    for (int iblot = 0; iblot < HUDBLOT_COUNT; iblot++) {
        HUDBLOT *blot = &psw->ahudblot[iblot];
        SPRITEMOVIE *movie = (SPRITEMOVIE *)blot->plo;
        if (movie == 0 || IsBlotMovieDrawn((BLOT *)movie) == 0) {
            blot->fresh = 1;
        } else {
            if (blot->fresh != 0) {
                movie->pxf->f = level;
                blot->velocity = 0.0f;
                blot->fresh = 0;
            } else {
                movie->pxf->f = ApproachValueClampingVelocity(movie->pxf->f, blot->velocity, level, g_2dded0.dt, (SMPA20F7E0 *)&D_002C3E88, &blot->velocity);
            }
            level += D_002C3E80;
            if (iblot == HUDBLOT_COUNT - 1) {
                float now = g_2dded0.t;
                float remaining = psw->tEmit - now;
                int secondsLeft = (int)ClampLow(remaining, 0.0f);
                if (secondsLeft != psw->emitStamp) {
                    int kind = 0x31;
                    if (secondsLeft & 1) kind = 0x30;
                    SetEmitterUnpositioned(NewEmitter(kind), 0);
                    psw->emitStamp = secondsLeft;
                }
            }
        }
    }
}
}
