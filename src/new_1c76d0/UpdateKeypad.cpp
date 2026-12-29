// SPDX-License-Identifier: GPL-3.0-or-later
#include "keypad.h"
extern "C" {
s32 FIsJsgActive(struct JSG *jsg);
void SetVaultOpen(int);
struct SO;
void UpdateSo(SO *pso);
void UpdateKeypadInput(KEYPAD *);
void Keypad_SetState(KEYPAD *, int);
void UpdateKeypad(KEYPAD *pkeypad)
{
    UpdateSo(pkeypad);
    int state;
    do {
        state = pkeypad->state;
        switch (state) {
        case KEYPAD_Approach:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0)
                Keypad_SetState(pkeypad, KEYPAD_Entry);
            break;
        case KEYPAD_Entry:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0) {
                if (pkeypad->codeEntered == pkeypad->code)
                    Keypad_SetState(pkeypad, KEYPAD_Correct);
                else
                    Keypad_SetState(pkeypad, KEYPAD_Wrong);
            } else {
                UpdateKeypadInput(pkeypad);
            }
            break;
        case KEYPAD_Wrong:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0)
                Keypad_SetState(pkeypad, KEYPAD_Idle);
            break;
        case KEYPAD_Correct:
            if (pkeypad->jsg == 0 || FIsJsgActive(pkeypad->jsg) == 0) {
                SetVaultOpen(1);
                Keypad_SetState(pkeypad, KEYPAD_Open);
            }
            break;
        }
    } while (pkeypad->state != state);
}
}
