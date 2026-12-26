#include "sly2.h"
#include "blot.h"
#include "jt.h"
#include "sw.h"
#include "meter.h"
static inline void SetMeterIds(METER *self, int first, int second, int third, int fourth, int fifth)
{
    self->alabel[0] = first;
    self->alabel[1] = second;
    self->alabel[2] = third;
    self->alabel[3] = fourth;
    self->alabel[4] = fifth;
}
extern "C" {
extern SW B_003DD490;
BLOT *PloFindSwObject_thunk(SW *, int, int, int);
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(void *, int);
int GetJtPower(JT *);
void SeekBlotLabel(float, BLOT *, int);
void PlayBlotSpriteLabel(BLOT *, int);
void InitMeter(METER *meter)
{
    BLOT *blot = PloFindSwObject_thunk(&B_003DD490, 0x405, 0x36B, 0);
    meter->state = 0;
    meter->pjt = 0;
    meter->pblot = blot;
    PO *focus = PpoSwFocusBase(&B_003DD490);
    if (focus != 0 && FIsBasicDerivedFrom(focus, 0x34) != 0)
        meter->pjt = (JT *)focus;
    if (meter->pjt == 0) {
        meter->power = meter->powerGoal = meter->health = meter->healthGoal = 0.0f;
    } else {
        float fill = (float)*meter->pjt->pnHealth / (float)meter->pjt->field_0xDFC;
        meter->healthGoal = fill;
        meter->health = fill;
        float power = (float)GetJtPower(meter->pjt) / (float)meter->pjt->nPowerMax;
        meter->powerGoal = power;
        meter->power = power;
        if (FIsBasicDerivedFrom(meter->pjt, 0x37) != 0)
            SetMeterIds(meter, 0x347, 0x348, 0x349, 0x34A, 0x34B);
        else if (FIsBasicDerivedFrom(meter->pjt, 0x36) != 0)
            SetMeterIds(meter, 0x342, 0x343, 0x344, 0x345, 0x346);
        else
            SetMeterIds(meter, 0x33D, 0x33E, 0x33F, 0x340, 0x341);
        BLOT *target = meter->pblot;
        if (target != 0) {
            target->Select(meter->alabel[0]);
            PlayBlotSpriteLabel(meter->pblot, 0x34F);
            PlayBlotSpriteLabel(meter->pblot, 0x350);
            SeekBlotLabel(1.0f - meter->health, meter->pblot, 0x34F);
            SeekBlotLabel(1.0f - meter->power, meter->pblot, 0x350);
        }
    }
}
}
