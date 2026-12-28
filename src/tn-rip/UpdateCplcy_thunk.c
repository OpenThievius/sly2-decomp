/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

void UpdateCplcy(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy);

void UpdateCplcy_thunk(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy) {
    UpdateCplcy(pcplcy, pcpdefi, pjoy);
}
