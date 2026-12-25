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

// BLOT::field_0x64, the state asked for
enum WantedBlotState {
    WANTED_BLOT_HIDDEN = 1,
    WANTED_BLOT_VISIBLE = 2
};

extern "C" {
void UpdateLo(BLOT *);
int FBlotLabelPlaying(BLOT *, int);
void SetTimerTimers__FP5TIMER6TIMERS(BLOT *, int);
void SetBlotBlots(BLOT *, int);
void UpdateRootSprite(void *, float);
extern float g_2ddf10; // the real frame's length
}

// Moves the blot toward the state asked for, through its appear and disappear labels when it has them; one that has shown
// its label, or shown long enough, asks to be hidden.
void UpdateBlotMovie(BLOT *blot)
{
    UpdateLo(blot);
    int state = blot->blots;
    if (state == BLOT_STATE_HIDDEN) {
        if (blot->field_0x64 == WANTED_BLOT_VISIBLE)
            state = (blot->labelAppear == -1) ? BLOT_STATE_VISIBLE : BLOT_STATE_APPEARING;
    } else if (blot->tLast != g_2dded0.tReal) {
        switch (state) {
        case BLOT_STATE_VISIBLE:
            if (!FBlotLabelPlaying(blot, blot->cur))
                SetTimerTimers__FP5TIMER6TIMERS(blot, WANTED_BLOT_HIDDEN);
            {
                float visibleTime = *(float *)&blot->field_0x8C;
                if (0.0f < visibleTime && visibleTime < g_2dded0.tReal - blot->time)
                    SetTimerTimers__FP5TIMER6TIMERS(blot, WANTED_BLOT_HIDDEN);
            }
            if (blot->field_0x64 == WANTED_BLOT_HIDDEN)
                state = (blot->labelDisappear == -1) ? BLOT_STATE_HIDDEN : BLOT_STATE_DISAPPEARING;
            break;
        case BLOT_STATE_APPEARING:
            if (!FBlotLabelPlaying(blot, blot->labelAppear)) {
                switch (blot->field_0x64) {
                case WANTED_BLOT_HIDDEN:
                    state = (blot->labelDisappear == -1) ? BLOT_STATE_HIDDEN : BLOT_STATE_DISAPPEARING;
                    break;
                case WANTED_BLOT_VISIBLE:
                    state = BLOT_STATE_VISIBLE;
                    break;
                }
            }
            break;
        case BLOT_STATE_DISAPPEARING:
            if (!FBlotLabelPlaying(blot, blot->labelDisappear)) {
                switch (blot->field_0x64) {
                case WANTED_BLOT_HIDDEN:
                    state = BLOT_STATE_HIDDEN;
                    break;
                case WANTED_BLOT_VISIBLE:
                    state = (blot->labelAppear == -1) ? BLOT_STATE_VISIBLE : BLOT_STATE_APPEARING;
                    break;
                }
            }
            break;
        }
    }
    SetBlotBlots(blot, state);
    if (blot->cur != -1) {
        blot->labelTime = blot->labelTime + g_2ddf10;
        UpdateRootSprite((void *)blot->asprite, g_2ddf10);
    }
}
