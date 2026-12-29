// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "murray.h"
struct SO;
extern "C" void AddSoGravityAcceleration(SO *pso);
struct STEP;
extern "C" void PresetStepAccel(STEP *pstep);
struct JMP;
extern "C" void bevy_player_p18_gadget_glide_force(JMP *pjmp);
void PresetJtAccelHide(JT *);
struct JTZAP;
extern "C" void PresetJtAccelZap(JTZAP *pzap);
extern "C" void PresetMurrayFlopAccel(MURRAY *);
extern "C" void PresetMurrayAccel(MURRAY *self) {
    if (self->state == MURRAYS_Pipe) {
        AddSoGravityAcceleration(self);
    } else {
        PresetStepAccel(self);
    }
    switch (self->state) {
    case MURRAYS_Jump:
        bevy_player_p18_gadget_glide_force((JMP *)self->PvJmp());
        return;
    case MURRAYS_Attach:
        PresetJtAccelHide((JT *)self->PvAttach());
        return;
    case MURRAYS_Zap:
        PresetJtAccelZap((JTZAP *)self->PvZap());
        return;
    case MURRAYS_Flop:
        PresetMurrayFlopAccel(self);
        return;
    case MURRAYS_Pipe:
        PresetJtAccelPipe((JT *)self->PvPipe());
        return;
    }
}
