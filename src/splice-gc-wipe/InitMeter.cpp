#include "sly2.h"
#include "blot.h"
#include "jt.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
#include "sw.h"
#include "meter.h"
extern "C" {
extern SW g_sw;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
PO *PpoSwFocusBase(SW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int GetJtPower(JT *);
void SeekBlotLabel(float, BLOT *, int);
void PlayBlotSpriteLabel(BLOT *, int);

// Finds the meter's blot and, when the focus is a player character, shows that character's health and power at once.
void InitMeter(METER *meter)
{
    BLOT *blot = (BLOT *)PloFindSwObject_thunk(&g_sw, 0x405, 0x36B, 0);
    meter->state = METERSTATE_Hidden;
    meter->pjt = 0;
    meter->pblot = blot;
    PO *focus = PpoSwFocusBase(&g_sw);
    if (focus != 0 && FIsBasicDerivedFrom(focus, CID_JT) != 0)
        meter->pjt = (JT *)focus;
    if (meter->pjt == 0) {
        meter->power = meter->powerGoal = meter->health = meter->healthGoal = 0.0f;
    } else {
        float health = (float)*meter->pjt->pnHealth / (float)meter->pjt->field_0xDFC;
        meter->healthGoal = health;
        meter->health = health;
        float power = (float)GetJtPower(meter->pjt) / (float)meter->pjt->nPowerMax;
        meter->powerGoal = power;
        meter->power = power;
        if (FIsBasicDerivedFrom(meter->pjt, CID_BENTLEY) != 0)
            SetMeterLabels(meter, 0x347, 0x348, 0x349, 0x34A, 0x34B);
        else if (FIsBasicDerivedFrom(meter->pjt, CID_MURRAY) != 0)
            SetMeterLabels(meter, 0x342, 0x343, 0x344, 0x345, 0x346);
        else
            SetMeterLabels(meter, 0x33D, 0x33E, 0x33F, 0x340, 0x341);
        BLOT *pblot = meter->pblot;
        if (pblot != 0) {
            pblot->Select(meter->alabel[0]);
            PlayBlotSpriteLabel(meter->pblot, METER_SPRITE_HEALTH);
            PlayBlotSpriteLabel(meter->pblot, METER_SPRITE_POWER);
            SeekBlotLabel(1.0f - meter->health, meter->pblot, METER_SPRITE_HEALTH);
            SeekBlotLabel(1.0f - meter->power, meter->pblot, METER_SPRITE_POWER);
        }
    }
}
}
