// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetmenu.h"
#include "shopmenu.h"
#include "blot.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
#include "meter.h"

// the rows of each character's page of the gadget menu
#define SLY_GADGET_ROWS 18
#define BENTLEY_GADGET_ROWS 9
#define MURRAY_GADGET_ROWS 8

extern GADGETDEF g_agadgetdef[];
extern GADGETMENUENTRY g_agadgetmenuSly[];
extern GADGETMENUENTRY g_agadgetmenuBentley[];
extern GADGETMENUENTRY g_agadgetmenuMurray[];
extern "C" {
int FGadgetAcquired(int);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void SeekBlotLabel(float, BLOT *, int);
void StopBlotSpriteLabel(BLOT *, int);
void PlayBlotSpriteLabel(BLOT *, int);
}

// Enters a state, selecting the blot label the state has, if any. Entering METERSTATE_Shown shows the power bar only when the
// character owns a gadget that uses power.
extern "C" void SetMeterState(METER *meter, unsigned state)
{
    if (meter->state == state) return;
    if (meter->pblot == 0) return;
    if (meter->state == METERSTATE_Damage || meter->state == METERSTATE_Field10C8) meter->pblot->Select(meter->alabel[0]);
    meter->state = state;
    if (state >= METERSTATE_Count) return;
    switch (state) {
    case METERSTATE_Hidden:
    case METERSTATE_Switch:
        meter->pblot->Select(meter->alabel[2]);
        break;
    case METERSTATE_Shown: {
        int count = 0;
        GADGETMENUENTRY *entries = 0;
        meter->pblot->Select(meter->alabel[0]);
        PlayBlotSpriteLabel(meter->pblot, METER_SPRITE_HEALTH);
        SeekBlotLabel(1.0f - meter->health, meter->pblot, METER_SPRITE_HEALTH);
        if (FIsBasicDerivedFrom(meter->pjt, CID_SLY)) { count = SLY_GADGET_ROWS; entries = g_agadgetmenuSly; }
        else if (FIsBasicDerivedFrom(meter->pjt, CID_BENTLEY)) { count = BENTLEY_GADGET_ROWS; entries = g_agadgetmenuBentley; }
        else if (FIsBasicDerivedFrom(meter->pjt, CID_MURRAY)) { count = MURRAY_GADGET_ROWS; entries = g_agadgetmenuMurray; }
        GADGETMENUENTRY *entry = entries;
        int found = 0;
        for (int index = 0; index < count; entry++, index++) {
            int gadget = entry->id;
            if (FGadgetAcquired(gadget)) {
                GADGETDEF definition = g_agadgetdef[gadget];
                if (definition.power > 0) { found = 1; break; }
            }
        }
        if (found) {
            PlayBlotSpriteLabel(meter->pblot, METER_SPRITE_POWER);
            SeekBlotLabel(1.0f - meter->power, meter->pblot, METER_SPRITE_POWER);
        } else {
            StopBlotSpriteLabel(meter->pblot, METER_SPRITE_POWER);
        }
        break;
    }
    case METERSTATE_Damage:
        meter->pblot->Select(meter->alabel[1]);
        break;
    case METERSTATE_Field10C8:
        meter->pblot->Select(meter->alabel[3]);
        break;
    case METERSTATE_FocusMode4:
        meter->pblot->Select(meter->alabel[4]);
        break;
    }
}
