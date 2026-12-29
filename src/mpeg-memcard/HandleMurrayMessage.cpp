// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "sw.h"
#include "asegmsg.h"
extern "C" {
struct CARRYTHROW;
void CarryThrow_Launch(CARRYTHROW *pcarry);
void HandleJtMessage(JT *, s32, void *);
struct LO;
s128 PosLoWorld(LO *plo);
void SetMurrayLiftState(MURRAY *, s32);
void SetMurrayState(MURRAY *, s32);
struct HITFX *SpawnSwHitFx(SW *, s32, QW, LO *);
void ThrowMurrayObject(MURRAY *);
void SetMurrayFlopState(MURRAY *, s32);
void TossMurrayObject(MURRAY *);
extern SW g_sw;
extern f32 RO_002C0990[];
extern f32 RO_002C099C;
void HandleMurrayMessage(MURRAY *pmurray, s32 msgid, ASEGMSG *pmsg) {
    HandleJtMessage(pmurray, msgid, pmsg);
    switch (msgid) {
    case 9:
        if ((pmsg->pasega == pmurray->field_0x1030) || (pmsg->pasega == pmurray->field_0x190C)) {
            switch (pmsg->event) {
            case 0x1A4:
                SetMurrayFlopState(pmurray, 1);
                break;
            case 0x1A5:
                SpawnSwHitFx(&g_sw, 0, PosLoWorld(pmurray), pmurray);
                break;
            case 0x1EB:
                switch (pmurray->state) {
                case MURRAYS_ThrowAim:
                    ThrowMurrayObject(pmurray);
                    break;
                case MURRAYS_Throw:
                    TossMurrayObject(pmurray);
                    break;
                case MURRAYS_CarryThrow:
                    CarryThrow_Launch((CARRYTHROW *)pmurray->PvCarry());
                    break;
                }
                break;
            case 0x1C6:
                pmurray->field_0x1448 = 1;
                break;
            case 0x1C8:
                if (pmurray->field_0x1450 == 0) {
                    SpawnSwHitFx(&g_sw, 0, PosLoWorld(pmurray), pmurray);
                    SetMurrayLiftState(pmurray, 1);
                }
                break;
            case 0x1C7:
                if (pmurray->field_0x1450 == 1) {
                    SetMurrayLiftState(pmurray, 2);
                }
                break;
            case 0x240:
                pmurray->field_0x1818 = 1;
                break;
            case 0x241:
                pmurray->field_0x181C = 1;
                break;
            case 0x242:
                pmurray->fCanChain = 1;
                break;
            }
        }
        break;
    case 10:
        if ((pmsg->pasega == pmurray->field_0x1034) && (pmurray->state == MURRAYS_Mash)) {
            if (pmsg->event != pmsg->eventPrevious) {
                switch (pmsg->event) {
                case 0x1D0:
                case 0x1CA:
                    SetMurrayState(pmurray, MURRAYS_Stand);
                    break;
                case 0x1CB: case 0x1CC: case 0x1CD: case 0x1CE: case 0x1CF: {
                    f32 timeLeft = RO_002C0990[pmurray->iMashLevel];
                    pmurray->field_0x1528 = timeLeft;
                    pmurray->tMashLeft = timeLeft;
                    pmurray->cMashLeft = (s32) (RO_002C099C * timeLeft);
                    break;
                }
            }
            }
        }
        break;
    }
}
}
