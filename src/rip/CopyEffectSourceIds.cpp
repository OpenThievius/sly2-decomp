// SPDX-License-Identifier: GPL-3.0-or-later
#include "ripkinds.h"
extern "C" {
void func_001CE9B8(struct RIP *effect, struct EMITB *record);

/* Hands a projectile effect the words of the spawn record that made it. */
void CopyEffectSourceIds(FLYING *effect, EMITB *record) {
    func_001CE9B8(effect, record);
    effect->oidHitMark = record->pinfo->field_0xC;
    effect->facesCamera = record->params.payload;
}

}
