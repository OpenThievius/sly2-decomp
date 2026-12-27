// SPDX-License-Identifier: GPL-3.0-or-later
#include "keypad.h"
extern "C" {
int FIsJsgActive(int);
void SetVaultOpen(int);
struct SO;
void UpdateSo(SO *pso);
void func_001C84D8(KEYPAD *);
void func_001C8730(KEYPAD *, int);
void func_001C8350(KEYPAD *pkeypad)
{
    UpdateSo(pkeypad);
    int state;
    do {
        state = pkeypad->state;
        switch (state) {
        case KEYPAD_Approach:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0)
                func_001C8730(pkeypad, KEYPAD_Entry);
            break;
        case KEYPAD_Entry:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0) {
                if (pkeypad->codeEntered == pkeypad->code)
                    func_001C8730(pkeypad, KEYPAD_Correct);
                else
                    func_001C8730(pkeypad, KEYPAD_Wrong);
            } else {
                func_001C84D8(pkeypad);
            }
            break;
        case KEYPAD_Wrong:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0)
                func_001C8730(pkeypad, KEYPAD_Idle);
            break;
        case KEYPAD_Correct:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0) {
                SetVaultOpen(1);
                func_001C8730(pkeypad, KEYPAD_Open);
            }
            break;
        }
    } while (pkeypad->state != state);
}
}
