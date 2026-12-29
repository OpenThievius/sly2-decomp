// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "clock.h"
#include "joy.h"
#include "shopmenu.h"
/* the emitter started when a gadget is refused */
#define EMITTER_GADGET_REFUSED 0x2E
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
int GetJtPower(JT *);
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct AMB;
struct LO;
extern GADGETDEF g_agadgetdef[];
extern int g_agrfbtnGadgetSlot[];
void UpdateJtGadgets(JT *self)
{
    if (self->pjoy) {
        for (int index = 0; index < 3; index++) {
            int button = g_agrfbtnGadgetSlot[index];
            GADGETSLOT *slot = &self->aslot[index];
            int gadget = slot->gadget;
            switch (slot->state) {
            case 0:
                if (FButtonPressedWithin(self->pjoy, button, 0.15f)) {
                    if (!self->FCanUseGadget(gadget)) {
                        SetEmitterUnpositioned(NewEmitter(EMITTER_GADGET_REFUSED), 0);
                    } else if (GetJtPower(self) < g_agadgetdef[gadget].power) {
                        SetEmitterUnpositioned(NewEmitter(EMITTER_GADGET_REFUSED), 0);
                        self->tPowerUse = g_2dded0.t;
                    } else {
                        SetJtGadgetSlotState(self, slot, g_agadgetdef[gadget].slotState);
                    }
                }
                break;
            case 1:
                if (!((self->pjoy->grfbtn & button) && self->FCanUseGadget(gadget))) {
                    SetJtGadgetSlotState(self, slot, 0);
                } else {
                    self->DrainGadget(slot);
                }
                break;
            }
        }
    }
}
}
