#include "types.h"
struct ALARM;
struct SGG {
    u8 unknown_0x0[0x84];
    int calarm;
    ALARM *aalarm[8];
};

/* Adds the alarm to the list unless it is there or the list is full. */
void EnsureSggAlarm(SGG *psgg, ALARM *palarm)
{
    for (int ialarm = 0; ialarm < psgg->calarm; ialarm++) {
        if (psgg->aalarm[ialarm] == palarm)
            return;
    }
    if ((unsigned)psgg->calarm < 8)
        psgg->aalarm[psgg->calarm++] = palarm;
}
