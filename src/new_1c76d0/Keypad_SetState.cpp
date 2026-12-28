// SPDX-License-Identifier: GPL-3.0-or-later
#include "keypad.h"
#include "clock.h"

extern "C" {
struct SNDSYSTEM;
void StopStream(SNDSYSTEM *stream);
struct JSG;
void StopJsg(JSG *pjsg);
void StartJsg(struct JSG *pjsg, struct LO *ploSubject);
int StartStream(void *, int, int);
void SetGadgetAcquired(int, int);
struct SW;
void IncrementSwBinocCount(SW *psw);
void DecrementSwBinocCount(SW *psw);
void IncrementSwShowCount(SW *psw);
void DecrementSwShowCount(SW *psw);
void Keypad_SetCellState(KEYPAD *pkeypad, int state);
extern SNDSYSTEM g_sndsystem;
extern SW g_sw;
}

extern "C" void Keypad_SetState(KEYPAD *pkeypad, int state)
{
    if (state == pkeypad->state) return;
    if (pkeypad->stream != 0) {
        StopStream(&g_sndsystem);
        pkeypad->stream = 0;
    }
    if (pkeypad->jsg != 0) StopJsg((JSG *)pkeypad->jsg);
    switch (pkeypad->state) {
    case KEYPAD_Entry:
        Keypad_SetCellState(pkeypad, KEYCELL_Nil);
        DecrementSwShowCount(&g_sw);
        break;
    case KEYPAD_Correct:
        if (pkeypad->gadget != -1) SetGadgetAcquired(pkeypad->gadget, 1);
        if (pkeypad->streamA != 0) pkeypad->stream = StartStream(&g_sndsystem, pkeypad->streamA, 1);
        break;
    case KEYPAD_Idle:
        if (pkeypad->ppoUser != 0) IncrementSwBinocCount(&g_sw);
        break;
    }
    pkeypad->state = state;
    pkeypad->tState = g_2dded0.t;
    switch (state) {
    case KEYPAD_Nil:
        return;
    case KEYPAD_Entry:
        pkeypad->icell = 5;
        Keypad_SetCellState(pkeypad, KEYCELL_Move);
        IncrementSwShowCount(&g_sw);
        if (pkeypad->streamB != 0) pkeypad->stream = StartStream(&g_sndsystem, pkeypad->streamB, 0);
        break;
    case KEYPAD_Approach:
        pkeypad->SetPlayable(1);
        break;
    case KEYPAD_Idle:
    case KEYPAD_Open:
        if (pkeypad->ppoUser != 0) {
            pkeypad->ppoUser->SetPlayable(1);
            pkeypad->ppoUser = 0;
            DecrementSwBinocCount(&g_sw);
        }
        break;
    }
    pkeypad->jsg = pkeypad->ajsg[pkeypad->state];
    if (pkeypad->jsg != 0) StartJsg((JSG *)pkeypad->jsg, pkeypad->ppoUser);
}
