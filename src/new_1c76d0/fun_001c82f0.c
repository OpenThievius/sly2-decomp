/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "keypad.h"
#include "soproperty.h"

struct SO;
s32 FVaultOpen(void);
void PostSoLoad(struct SO *pso);
void SetSoProperties(struct SO *pso, int cproperty, const SOPROPERTY *aproperty);
void func_001C8730(struct KEYPAD *pkeypad, int state);
struct XF *func_001F4C58(struct SO *pso, int oid, int dof);
extern SOPROPERTY D_002C0EC8[24];

void func_001C82F0(struct KEYPAD *pkeypad) {
    PostSoLoad((struct SO *)pkeypad);
    SetSoProperties((struct SO *)pkeypad, 0x18, D_002C0EC8);
    pkeypad->pxf = func_001F4C58((struct SO *)pkeypad, 0x645, 1);
    func_001C8730(pkeypad, (FVaultOpen() == 0) ? 0 : 5);
}
