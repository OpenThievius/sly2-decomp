// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "clock.h"
#include "joy.h"
#include "keypad.h"

struct ASEGA;
struct SGG;

extern "C" {
void EnsureSggAlarm__FP3SGGP5ALARM(SGG *psgg, int alarm);
s32 FAsegaGone(ASEGA *asega);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
void Keypad_SetCellState(KEYPAD *pkeypad, int stateCell);
extern QW g_aposKeypadCell[9]; /* the stick's direction for each of the nine cells */
extern const float D_002C0FE8;
}

/* the keypad's cells: the stick picks one, a button presses it, and the lock opens when codeEntered equals code */
extern "C" void UpdateKeypadInput(KEYPAD *pkeypad)
{
    int statePrev;
    do {
        statePrev = pkeypad->stateCell;
        if (FButtonPressedWithin(pkeypad->pjoy, 0x30, 0.0f)) {
            EnsureSggAlarm__FP3SGGP5ALARM((SGG *)pkeypad->jsg, 0x655);
            Keypad_SetCellState(pkeypad, KEYCELL_Done);
        }
        switch (pkeypad->stateCell) {
        case KEYCELL_Select:
            if (FButtonPressedWithin(pkeypad->pjoy, 0xC0, 0.0f)) {
                Keypad_SetCellState(pkeypad, KEYCELL_Press);
            } else {
                int cellPrev = pkeypad->icell;
                float distMin = 3.402823466e+38f;
                int cellNearest = -1;
                VECTORQW stick;
                stick.q = VectorFromFloats3(pkeypad->pjoy->xLeft, pkeypad->pjoy->yLeft, 0.0f);
                for (unsigned cell = 0; cell < 9; cell++) {
                    float dist = LaneX(SqrtX(SquaredLength(VectorSub(stick.q, g_aposKeypadCell[cell]))));
                    if (cell == pkeypad->icell)
                        dist *= D_002C0FE8;
                    if (dist < distMin) {
                        distMin = dist;
                        cellNearest = cell;
                    }
                }
                if (cellNearest != cellPrev) {
                    pkeypad->icell = cellNearest;
                    Keypad_SetCellState(pkeypad, KEYCELL_Move);
                }
            }
            break;
        case KEYCELL_Move: {
            float t = g_2dded0.t;
            if (pkeypad->pxf->tArrive <= t)
                Keypad_SetCellState(pkeypad, KEYCELL_Select);
            break;
        }
        case KEYCELL_Press:
            if (pkeypad->hAsega == 0 || FAsegaGone((ASEGA *)pkeypad->hAsega)) {
                int codeEntered = pkeypad->codeEntered * 10 % 1000 + 1;
                codeEntered += pkeypad->icell;
                pkeypad->codeEntered = codeEntered;
                if (codeEntered == pkeypad->code) {
                    EnsureSggAlarm__FP3SGGP5ALARM((SGG *)pkeypad->jsg, 0x655);
                    Keypad_SetCellState(pkeypad, KEYCELL_Done);
                } else {
                    Keypad_SetCellState(pkeypad, KEYCELL_Select);
                }
            }
            break;
        }
    } while (pkeypad->stateCell != statePrev);
}
