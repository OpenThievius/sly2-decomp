/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "crv.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" {

void func_001A6178(struct CRV *crv);
void AppendDlEntry(struct DL *, void *);

void AddCrv(struct CRV *crv) {
    func_001A6178(crv);
    AppendDlEntry(&B_003DD490.dlCrv, crv);
}
}
