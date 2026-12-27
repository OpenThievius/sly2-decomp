#include "types.h"
#include "guard.h"
#include "clock.h"
extern "C" void SetAlertState(ALERT *, int);
extern "C" void AddAlertGuard(ALERT *alert, STEPGUARD *pguard) {
    if (alert->cguard == 0) {
        alert->tStart = g_2dded0.t;
        SetAlertState(alert, 0);
    }
    int count = alert->cguard;
    alert->apguard[count] = pguard;
    alert->cguard = count + 1;
}
