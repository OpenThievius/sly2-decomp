/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
struct ASEGA;
struct SO;
struct GOALSTACK;

void GoalStack_Clear(struct GOALSTACK *stack);
void RemoveSoLoHierarchy(struct SO *pso);
void RetractAsegaHandle(struct ASEGA **ppasega);

void RemoveJt(struct JTVIEW *pjt) {
    RemoveSoLoHierarchy((struct SO *)pjt);
    RetractAsegaHandle((struct ASEGA **)&pjt->pasegaHandle);
    RetractAsegaHandle((struct ASEGA **)&pjt->pasegaHandle2);
    GoalStack_Clear(&pjt->goalstack);
}
