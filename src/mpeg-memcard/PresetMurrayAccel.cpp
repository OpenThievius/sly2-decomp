// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "murray.h"
extern "C" void AddSoGravityAcceleration(MURRAY *);
extern "C" void PresetStepAccel(MURRAY *);
extern "C" void bevy_player_p18_gadget_glide_force(void *);
void PresetJtAccelHide(JT *);
extern "C" void PresetJtAccelZap(void *);
extern "C" void func_001B6CC0(MURRAY *);
void PresetMurrayAccel(MURRAY *self) {
    if (self->state == MURRAYS_Pipe) {
        AddSoGravityAcceleration(self);
    } else {
        PresetStepAccel(self);
    }
    switch (self->state) {
    case MURRAYS_Jump:
        bevy_player_p18_gadget_glide_force(self->PvJmp());
        return;
    case MURRAYS_Attach:
        PresetJtAccelHide((JT *)self->PvAttach());
        return;
    case MURRAYS_Zap:
        PresetJtAccelZap(self->PvZap());
        return;
    case MURRAYS_Flop:
        func_001B6CC0(self);
        return;
    case MURRAYS_Pipe:
        PresetJtAccelPipe((JT *)self->PvPipe());
        return;
    }
}
