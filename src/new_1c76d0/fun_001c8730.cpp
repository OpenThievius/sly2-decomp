// SPDX-License-Identifier: GPL-3.0-or-later
#include "keypad.h"
#include "clock.h"

extern "C" {
struct SNDSYSTEM;
void StopStream(SNDSYSTEM *stream);
struct JSG;
void StopJsg(JSG *pjsg);
void StartJsg(int, PO *);
int StartStream(void *, int, int);
void SetGadgetAcquired(int, int);
struct SW;
void IncrementSwBinocCount(SW *psw);
void DecrementSwBinocCount(SW *psw);
void IncrementSwShowCount(SW *psw);
void DecrementSwShowCount(SW *psw);
void func_001C8918(KEYPAD *pkeypad, int state);
extern SNDSYSTEM B_003DD040;
extern SW B_003DD490;
}

extern "C" void func_001C8730(KEYPAD *pkeypad, int state)
{
    if (state == pkeypad->state) return;
    if (pkeypad->stream != 0) {
        StopStream(&B_003DD040);
        pkeypad->stream = 0;
    }
    if (pkeypad->jsg != 0) StopJsg((JSG *)pkeypad->jsg);
    switch (pkeypad->state) {
    case KEYPAD_Entry:
        func_001C8918(pkeypad, KEYCELL_Nil);
        DecrementSwShowCount(&B_003DD490);
        break;
    case KEYPAD_Correct:
        if (pkeypad->gadget != -1) SetGadgetAcquired(pkeypad->gadget, 1);
        if (pkeypad->streamA != 0) pkeypad->stream = StartStream(&B_003DD040, pkeypad->streamA, 1);
        break;
    case KEYPAD_Idle:
        if (pkeypad->ppoUser != 0) IncrementSwBinocCount(&B_003DD490);
        break;
    }
    pkeypad->state = state;
    pkeypad->tState = g_2dded0.t;
    switch (state) {
    case KEYPAD_Nil:
        return;
    case KEYPAD_Entry:
        pkeypad->icell = 5;
        func_001C8918(pkeypad, KEYCELL_Move);
        IncrementSwShowCount(&B_003DD490);
        if (pkeypad->streamB != 0) pkeypad->stream = StartStream(&B_003DD040, pkeypad->streamB, 0);
        break;
    case KEYPAD_Approach:
        pkeypad->SetPlayable(1);
        break;
    case KEYPAD_Idle:
    case KEYPAD_Open:
        if (pkeypad->ppoUser != 0) {
            pkeypad->ppoUser->SetPlayable(1);
            pkeypad->ppoUser = 0;
            DecrementSwBinocCount(&B_003DD490);
        }
        break;
    }
    pkeypad->jsg = pkeypad->ajsg[pkeypad->state];
    if (pkeypad->jsg != 0) StartJsg(pkeypad->jsg, pkeypad->ppoUser);
}
