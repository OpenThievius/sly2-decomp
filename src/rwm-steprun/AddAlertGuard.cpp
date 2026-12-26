#include "types.h"
#include "guard.h"
extern "C" { void SetAlertState(char *, int); extern float g_2dded0; }
extern "C" void AddAlertGuard(ALERT *alert, STEPGUARD *pguard) {
    if (alert->cguard == 0) { alert->tStart = g_2dded0; SetAlertState((char *)alert, 0); }
    int n = alert->cguard;
    alert->apguard[n] = pguard;
    alert->cguard = n + 1;
}
