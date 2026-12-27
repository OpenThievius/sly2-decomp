/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"

/* oid and nArg go straight through to FAddAshOid: the wrapper passes them on unchanged */
void AddBtnAseg(struct BTN *pbtn, s32 oid, s32 nArg) {
    FAddAshOid(&pbtn->ashOn, oid, nArg);
}
