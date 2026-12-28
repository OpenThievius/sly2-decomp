/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

struct MQOWNER;
struct STEP;
void AdjustStepXps(struct STEP *step);
struct MQOWNER;
void DropJmpLedgeContacts(struct MQOWNER *powner);

void AdjustJtXps(struct JTVIEW *pjt) {
    AdjustStepXps((struct STEP *)pjt);
    if (pjt->jmpState != -1) {
        DropJmpLedgeContacts((struct MQOWNER *)pjt->jmp);
    }
}
