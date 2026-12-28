/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
struct TN;

struct SW;

struct JTVIEW *PpoSwFocusBase(struct SW *psw);
void SetCameraZoneForcedState(struct TN *tn, int state);
extern struct SW g_sw;

void SetJtOverrideTn(struct JTVIEW *pjt, struct TN *ptnNew) {
    struct JTVIEW *pjtFocus = PpoSwFocusBase(&g_sw);
    struct TN *ptnOld;
    if (pjtFocus == pjt) {
        ptnOld = pjtFocus->ptnOverride;
        if (ptnOld != 0) {
            SetCameraZoneForcedState(ptnOld, 0);
        }
        pjtFocus->ptnOverride = ptnNew;
        if (ptnNew != 0) {
            SetCameraZoneForcedState(ptnNew, 1);
        }
    }
}
