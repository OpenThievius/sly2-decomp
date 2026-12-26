// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "clock.h"
#include "joy.h"
#include "shopmenu.h"
/* a gadget slot as UpdateJtGadgets reads it: GADGETSLOT's word at 4 is the slot's state here (jt.h declares it as the pool pointer UseSlyGadget leases from) */
struct SLOT141A50 { int id; int state; int unknown_0x8; };
extern "C" {
int FButtonPressedWithin(JOY *, int, float);
int GetJtPower(JT *);
void *NewEmitter(int);
void SetEmitterUnpositioned(void *, int);
void SetJtGadgetSlotState(JT *, SLOT141A50 *, int);
extern GADGETDEF D_002BCD00[];
extern int D_002C3258[];
void UpdateJtGadgets(JT *self)
{
    if (self->pjoy) {
        for (int index = 0; index < 3; index++) {
            int button = D_002C3258[index];
            SLOT141A50 *slot = (SLOT141A50 *)&self->aslot[index];
            int gadget = slot->id;
            switch (slot->state) {
            case 0:
                if (FButtonPressedWithin(self->pjoy, button, 0.15f)) {
                    if (!self->FCanUseGadget(gadget)) {
                        SetEmitterUnpositioned(NewEmitter(0x2E), 0);
                    } else if (GetJtPower(self) < D_002BCD00[gadget].power) {
                        SetEmitterUnpositioned(NewEmitter(0x2E), 0);
                        self->field_0x1304 = g_2dded0.t;
                    } else {
                        SetJtGadgetSlotState(self, slot, D_002BCD00[gadget].slotState);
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
