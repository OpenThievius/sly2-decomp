#include "sly2.h"
#include "sohitturner.h"
/* retail's mangled name takes a DIALOG; the vtable that holds this is SOHITTURNER's (class 74, slot 61) */
struct DIALOG;
int FIgnoreSoIntersection(DIALOG *, SO *);
int UntriggerDialog(DIALOG *pdialog, SO *psoOther)
{
    SO *pso = ((SOHITTURNER *)pdialog)->psoIgnore;
    if (pso) {
        if (psoOther->poxa == pso->poxa)
            return 3;
    }
    return FIgnoreSoIntersection(pdialog, psoOther);
}
