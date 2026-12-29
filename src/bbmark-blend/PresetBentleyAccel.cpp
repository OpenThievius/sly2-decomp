/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "bentley.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"

extern "C" {
struct JMP;
struct SO;
void AddSoGravityAcceleration(SO *pso);
struct STEP;
void PresetStepAccel(STEP *pstep);
void bevy_player_p18_gadget_glide_force(JMP *pjmp);
void PresetJtAccelZap(void *);
void AddSoAcceleration(SO *, QW);
extern float D_FLT_002BC990;
}
void PresetJtAccelHide(JT *);

extern "C" void PresetBentleyAccel(BENTLEY *pbentley, float dt)
{
    if (pbentley->state == 0xD)
        AddSoGravityAcceleration(pbentley);
    else
        PresetStepAccel(pbentley);
    switch (pbentley->state) {
    case 2:
        bevy_player_p18_gadget_glide_force((JMP *)pbentley->PvJmp());
        break;
    case 3:
        PresetJtAccelHide((JT *)pbentley->PvAttach());
        break;
    case 4:
        PresetJtAccelZap(pbentley->PvZap());
        break;
    case 0xD:
        PresetJtAccelPipe((JT *)pbentley->PvPipe());
        break;
    case 6:
        if (pbentley->field_0x16B0 == 2) {
            VectorHolder scale = VectorHolderMoveFloat(-D_FLT_002BC990);
            AddSoAcceleration(pbentley, VectorScaleX(pbentley->GetVelocityVec(), scale.m_q));
        }
        break;
    }
}
