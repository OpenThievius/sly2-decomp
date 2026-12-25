#include "sly2.h"
#include "sw.h"
#include "blot.h"
#include "clock.h"

// BLOT::blots
enum BlotState {
    BLOT_STATE_RELEASED,
    BLOT_STATE_HIDDEN,
    BLOT_STATE_VISIBLE,
    BLOT_STATE_APPEARING,
    BLOT_STATE_DISAPPEARING
};

#define ACTIVE_BLOT_MIN_ORDER 0x10 // the blots from here on are counted while they show
#define CLOCK_RATE_BLOTS 7         // the clock's rate factor the blots that stop the game set

extern SW B_003DD490;
extern int g_2dd318; // how many blots stop the game clock
extern int g_2be538; // the frame count
extern "C" {
void SetClockRate(void *, int, float);
void PrepareBlotMovie(BLOT *);
void ReleaseBlotMovie(BLOT *);
void StopBlotLabel(BLOT *);
void PlayBlotLabel(BLOT *, int);

// Changes the blot's state: loads or lets go of its movie, stops the game clock while it shows (when it is to) and plays
// the state's label.
void SetBlotState(BLOT *blot, int state)
{
    if (blot->blots == state)
        return;
    if (blot->order >= ACTIVE_BLOT_MIN_ORDER) {
        if (blot->blots < BLOT_STATE_VISIBLE && state >= BLOT_STATE_VISIBLE)
            B_003DD490.cblotActive++;
        else if (state < BLOT_STATE_VISIBLE && blot->blots >= BLOT_STATE_VISIBLE)
            B_003DD490.cblotActive--;
    }
    if (blot->fSlowsClock) {
        if (blot->blots < BLOT_STATE_VISIBLE && state >= BLOT_STATE_VISIBLE) {
            if (++g_2dd318 == 1)
                SetClockRate(&g_2dded0, CLOCK_RATE_BLOTS, 0.0f);
        } else if (state < BLOT_STATE_VISIBLE && blot->blots >= BLOT_STATE_VISIBLE) {
            if (--g_2dd318 == 0)
                SetClockRate(&g_2dded0, CLOCK_RATE_BLOTS, 1.0f);
        }
    }
    if (blot->blots == BLOT_STATE_RELEASED)
        PrepareBlotMovie(blot);
    blot->blots = state;
    blot->time = g_2dded0.tReal;
    blot->tagState = g_2be538;
    switch (state) {
    case BLOT_STATE_RELEASED:
        ReleaseBlotMovie(blot);
        break;
    case BLOT_STATE_HIDDEN:
        StopBlotLabel(blot);
        break;
    case BLOT_STATE_VISIBLE:
        PlayBlotLabel(blot, blot->labelVisible);
        break;
    case BLOT_STATE_APPEARING:
        PlayBlotLabel(blot, blot->labelAppear);
        break;
    case BLOT_STATE_DISAPPEARING:
        PlayBlotLabel(blot, blot->labelDisappear);
        break;
    }
}
}
