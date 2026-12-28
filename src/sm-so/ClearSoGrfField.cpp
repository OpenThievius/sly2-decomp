// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "lo.h"
#include "so.h"
#include "grfentry.h"

extern "C" void ClearSoGrfField(SO *pso, unsigned mask)
{
    CListWalk walk(&pso->dlChild);
    if (!(pso->grfSw & 1))
        pso->pgrfentry->grf &= ~mask;
    else
        pso->grfSw &= ~mask;
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext)
        plo->ClearGrfField(mask);
}
