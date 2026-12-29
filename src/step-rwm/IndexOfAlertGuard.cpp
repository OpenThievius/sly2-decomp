#include "sly2.h"
#include "stepguard.h"
extern "C" int IndexOfAlertGuard(ALERT *owner, STEPGUARD *guard)
{
    for (int index = 0; index < owner->cguard; index++) {
        if (guard == owner->apguard[index])
            return index;
    }
    return -1;
}
