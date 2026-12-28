/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

void GoalStack_Clear(struct GOALSTACK *stack);
void RemoveSoLoHierarchy(struct SO *pso);
void RetractAsegaHandle(struct ASEGA **ppasega);
void SetGuardAlertObject(struct STEPGUARDVIEW *, struct BASIC *);

void RemoveStepguardLoHierarchy(struct STEPGUARDVIEW *pguard) {
    RemoveSoLoHierarchy(pguard);
    SetGuardAlertObject(pguard, 0);
    GoalStack_Clear(&pguard->goalstack);
    RetractAsegaHandle(&pguard->pasega);
}
