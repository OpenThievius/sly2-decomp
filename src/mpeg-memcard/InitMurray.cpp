// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
/* JT's fields 0x10A8 to 0x10B4, addressed from the first */
struct JTTUNING {
    f32 field_0x0;
    s32 field_0x4;
    f32 field_0x8;
    f32 field_0xC;
};
extern "C" void InitJt(JT *);
struct JUMPANIM;
struct RUNBLEND;
struct ALO;
extern "C" void InitRunBlend(RUNBLEND *, ALO *, int);
extern "C" void func_0020BD78(struct JUMPANIM *pjumpanim);
struct CARRYTHROW;
extern "C" void CarryThrow_Init(CARRYTHROW *pcarry, JT *pjtOwner);
extern "C" void *g_2f7900;
extern "C" void InitMurray(MURRAY *murray)
{
    InitJt(murray);
    murray->field_0x220 = 50.0f;
    murray->field_0x13D8 = -1;
    murray->field_0x1810 = -1;
    murray->field_0x1840 = -1;
    murray->state = -1;
    murray->field_0x144C = -1;
    murray->field_0x1450 = -1;
    murray->iapasegByIndex = -1;
    murray->field_0x17F4 = -1;
    murray->field_0x1410 = 1500.0f;
    murray->field_0x1414 = 3500.0f;
    murray->field_0x103C = 60.0f;
    murray->field_0x1048 = 125.0f;
    InitRunBlend((RUNBLEND *)murray->runBlendA, (ALO *)murray, 0x15);
    InitRunBlend((RUNBLEND *)murray->runBlendCarry, (ALO *)murray, 0x15);
    InitRunBlend((RUNBLEND *)murray->runBlendD, (ALO *)murray, 0x15);
    InitRunBlend((RUNBLEND *)murray->runBlendC, (ALO *)murray, 0x15);
    func_0020BD78((JUMPANIM *)murray->part1850);
    JTTUNING *tuning = (JTTUNING *)&murray->field_0x10A8;
    murray->field_0x1AC8 = -60.0f;
    murray->field_0x1434 = -60.0f;
    murray->field_0x1098 = -100.0f;
    murray->field_0x109C = 100.0f;
    murray->field_0x10A0 = 50.0f;
    murray->field_0x10A4 = -10.0f;
    murray->field_0x10A8 = 250.0f;
    tuning->field_0x8 = 1.0f;
    tuning->field_0x4 = 0;
    tuning->field_0xC = 4500.0f;
    CarryThrow_Init((CARRYTHROW *)murray->PvCarry(), (JT *)murray);
    murray->field_0x1000 = 4;
    g_2f7900 = murray;
}
