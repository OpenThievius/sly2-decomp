#include "m2c_macros.h"

QW PosLoWorld();                                    /* extern */
s32 PpathzoneFindPos(QW, s32);                      /* extern */
void SetSoPathzone(s32, s32);                       /* extern */

void UpdateSoPathzone(s32 arg0) {
    SetSoPathzone(arg0, PpathzoneFindPos(PosLoWorld(), 1));
}
