/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "keypad.h"
#include "soproperty.h"
struct KEYPAD;
struct SOPROPERTY;
struct XF;

struct SO;
s32 FVaultOpen(void);
void PostSoLoad(struct SO *pso);
void SetSoProperties(struct SO *pso, int cproperty, const struct SOPROPERTY *aproperty);
void Keypad_SetState(struct KEYPAD *pkeypad, int state);
struct XF *PxfFindSo(struct SO *pso, int oid, int dof);
extern SOPROPERTY g_asopropertyKeypad[24];

void PostKeypadLoad(struct KEYPAD *pkeypad) {
    PostSoLoad((struct SO *)pkeypad);
    SetSoProperties((struct SO *)pkeypad, 0x18, g_asopropertyKeypad);
    pkeypad->pxf = PxfFindSo((struct SO *)pkeypad, 0x645, 1);
    Keypad_SetState(pkeypad, (FVaultOpen() == 0) ? 0 : 5);
}
