/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void func_001A6178(void *);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachFlat_OnAdd(struct ATTACHFLAT *attach) {
    func_001A6178(attach);
    AppendDlEntry(&B_003E1408, attach);
}
