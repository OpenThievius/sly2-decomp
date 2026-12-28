/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void func_0017F138(struct SOHIT *psohit);
void func_0017F408(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);

void func_00181440(struct GRAB *grab) {
    func_0017F138(grab);
    func_0017F408(grab, 3, grab->aentry);
}
