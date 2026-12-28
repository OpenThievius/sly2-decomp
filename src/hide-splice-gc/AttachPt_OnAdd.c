/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void AddLoGrfEntry(struct ATTACHPT *);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachPt_OnAdd(struct ATTACHPT *attach) {
    AddLoGrfEntry(attach);
    AppendDlEntry(&B_003E1414, attach);
}
