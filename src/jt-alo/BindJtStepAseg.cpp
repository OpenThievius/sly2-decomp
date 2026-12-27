// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
extern "C" void *PasegAttachBase(void *, int *);
extern "C" void *bevy_player_p7_damage_1a23f8(void *, int *);
extern "C" void *func_0019C870(void *, int *);
extern "C" void func_00203D00(SLY *, void *, int);
void BindJtStepAseg(SLY *self) {
    int secondary = 0;
    void *paseg;
    switch (self->jts) {
    case 7:
        paseg = PasegAttachBase(self->PvAttach(), &secondary);
        break;
    case 4:
        paseg = bevy_player_p7_damage_1a23f8(self->PvZap(), &secondary);
        break;
    case 2:
        paseg = func_0019C870(self->PvJmp(), &secondary);
        break;
    case 21:
    case 22:
        paseg = self->apasegAttach[3];
        break;
    default:
        paseg = self->apasegJts[self->jts];
        break;
    }
    if (!paseg) paseg = self->apasegJts[0];
    func_00203D00(self, paseg, secondary);
}
