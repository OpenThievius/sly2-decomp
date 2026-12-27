/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void func_001A6178(void *);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachCrv_OnAdd(struct ATTACHCRV *attach) {
    func_001A6178(attach);
    AppendDlEntry(&B_003E13F0, attach);
}
