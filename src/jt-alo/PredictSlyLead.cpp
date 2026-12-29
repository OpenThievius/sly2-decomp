// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "lead.h"


struct LO;
extern "C" void PredictLoLead(LO *plo, LEAD *plead, float dt);

extern "C" void PredictSlyLead(SLY *self, LEAD *plead, float dt) {
    PredictLoLead(self, plead, dt);
    switch (self->jts) {
    case 0:
    case 1:
    case 5:
    case 10:
    case 12:
        plead->kind = 1;
        break;
    }
}
