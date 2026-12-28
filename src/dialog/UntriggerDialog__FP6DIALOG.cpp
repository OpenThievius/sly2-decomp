// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sohitturner.h"
/* the symbol names a DIALOG; the object is an SOHITTURNER */
struct DIALOG;
extern "C" int FIgnoreSoIntersection(DIALOG *, SO *);
int UntriggerDialog(DIALOG *pdialog, SO *psoOther)
{
    SO *psoIgnore = ((SOHITTURNER *)pdialog)->psoIgnore;
    if (psoIgnore && psoOther->poxa == psoIgnore->poxa)
        return 3;
    return FIgnoreSoIntersection(pdialog, psoOther);
}
