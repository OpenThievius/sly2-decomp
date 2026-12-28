// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "carrypart.h"
extern "C" void InitJt(JT *);
struct RUNBLEND;
struct ALO;
extern "C" void InitRunBlend(RUNBLEND *, ALO *, int);
extern "C" void bevy_player_p25_default(void *, void *);
extern "C" void Carry_Init(CARRYPART *pcarry);
extern "C" void SetStepSpinRatio__FP4STEPf(STEP *, float);
extern "C" SLY *g_2e1e40;
/* JT's four words from field_0x10A8, reached through one pointer */
struct TAIL10A8 { f32 field_0x0; s32 field_0x4; f32 field_0x8; f32 field_0xC; };
extern "C" void InitSly(SLY *sly)
{
    InitJt(sly);
    sly->rBounds = 15.0f;
    sly->jts = -1;
    sly->jtcs = -1;
    sly->field_0x18D0 = -1;
    InitRunBlend((RUNBLEND *)sly->PvPart1320(), (ALO *)sly, 0x6F);
    InitRunBlend((RUNBLEND *)sly->PvPart1C30(), (ALO *)sly, 0x6F);
    TAIL10A8 *tail = (TAIL10A8 *)&sly->field_0x10A8;
    sly->field_0x1098 = -100.0f;
    sly->field_0x109C = 100.0f;
    sly->field_0x10A0 = 50.0f;
    sly->field_0x10A4 = -10.0f;
    sly->field_0x10A8 = 250.0f;
    tail->field_0x8 = 1.0f;
    tail->field_0x4 = 0;
    tail->field_0xC = 4500.0f;
    SetStepSpinRatio__FP4STEPf(sly, 1.6f);
    sly->aslotSly[0].gadget = 0x1A;
    sly->aslotSly[1].gadget = 0x25;
    sly->aslotSly[2].gadget = 0x26;
    sly->aslotSly[3].gadget = 0x29;
    bevy_player_p25_default(sly->PvPart1FF0(), sly);
    sly->field_0x1000 = 1;
    sly->field_0x1020 = 200.0f;
    sly->keyHull = 0xC7;
    Carry_Init((CARRYPART *)sly->carry);
    g_2e1e40 = sly;
}
