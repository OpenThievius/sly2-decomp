// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
struct ATTACH;
extern "C" void *PasegAttachBase(ATTACH *attach, int *secondary);
struct JTZAP;
extern "C" void *bevy_player_p7_damage_1a23f8(JTZAP *pzap, int *out);
struct JMP;
extern "C" void *PasegJmpBase(JMP *pjmp, int *pgrf);
struct STEP;
struct GEOM;
extern "C" void SetStepHullPart(STEP *pstep, GEOM *pgeomSource, int fRecompute);
extern "C" void BindJtStepAseg(SLY *self) {
    int secondary = 0;
    void *paseg;
    switch (self->jts) {
    case 7:
        paseg = PasegAttachBase((ATTACH *)self->PvAttach(), &secondary);
        break;
    case 4:
        paseg = bevy_player_p7_damage_1a23f8((JTZAP *)self->PvZap(), &secondary);
        break;
    case 2:
        paseg = PasegJmpBase((JMP *)self->PvJmp(), &secondary);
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
    SetStepHullPart(self, (GEOM *)paseg, secondary);
}
