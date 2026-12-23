// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "clock.h"
#include "joy.h"
#include "keypad.h"

struct ASEGA;

extern "C" {
void EnsureSggAlarm__FP3SGGP5ALARM(int jsg, int alarm);
int FAsegaGone(ASEGA *pasega);
int FButtonPressedWithin(JOY *pjoy, int grfbtn, float dt);
void func_001C8918(KEYPAD *pkeypad, int stateCell);
extern QW D_002C0FF0[9]; /* the stick's direction for each of the nine cells */
extern const float D_002C0FE8;
}

/* the keypad's cells: the stick picks one, a button presses it, and the code is complete when target equals field_0x1F0 */
extern "C" void func_001C84D8(KEYPAD *pkeypad)
{
    int statePrev;
    do {
        statePrev = pkeypad->stateCell;
        if (FButtonPressedWithin(pkeypad->pjoy, 0x30, 0.0f)) {
            EnsureSggAlarm__FP3SGGP5ALARM(pkeypad->jsg, 0x655);
            func_001C8918(pkeypad, 3);
        }
        switch (pkeypad->stateCell) {
        case 0:
            if (FButtonPressedWithin(pkeypad->pjoy, 0xC0, 0.0f)) {
                func_001C8918(pkeypad, 2);
            } else {
                int cellPrev = pkeypad->cnt;
                float distMin = 3.402823466e+38f;
                int cellNearest = -1;
                unsigned cell = 0;
                VECTORQW stick;
                stick.q = VectorFromFloats3(pkeypad->pjoy->xLeft, pkeypad->pjoy->yLeft, 0.0f);
                for (; cell < 9; cell++) {
                    float dist = LaneX(SqrtX(SquaredLength(VectorSub(stick.q, D_002C0FF0[cell]))));
                    if (cell == pkeypad->cnt)
                        dist *= D_002C0FE8;
                    if (dist < distMin) {
                        distMin = dist;
                        cellNearest = cell;
                    }
                }
                if (cellNearest != cellPrev) {
                    pkeypad->cnt = cellNearest;
                    func_001C8918(pkeypad, 1);
                }
            }
            break;
        case 1: {
            float t = g_2dded0.t;
            if (pkeypad->pxf->tArrive <= t)
                func_001C8918(pkeypad, 0);
            break;
        }
        case 2:
            if (pkeypad->hAsega == 0 || FAsegaGone((ASEGA *)pkeypad->hAsega)) {
                int target = pkeypad->target * 10 % 1000 + 1;
                target += pkeypad->cnt;
                pkeypad->target = target;
                if (target == pkeypad->field_0x1F0) {
                    EnsureSggAlarm__FP3SGGP5ALARM(pkeypad->jsg, 0x655);
                    func_001C8918(pkeypad, 3);
                } else {
                    func_001C8918(pkeypad, 0);
                }
            }
            break;
        }
    } while (pkeypad->stateCell != statePrev);
}
