// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
struct SLY;
extern "C" void SetJtState(SLY *psly, int jtsNew, int jtbsNew);
void SetJtStateFromKind(JT *pjt, unsigned int nKind)
{
    switch (nKind) {
    case 0: SetJtState((SLY *)pjt, 0, -1); break;
    case 1: SetJtState((SLY *)pjt, 2, -1); break;
    case 2: SetJtState((SLY *)pjt, 7, -1); break;
    case 3: SetJtState((SLY *)pjt, 4, -1); break;
    case 4: SetJtState((SLY *)pjt, 0x12, -1); break;
    case 5: SetJtState((SLY *)pjt, 0x13, -1); break;
    case 6: SetJtState((SLY *)pjt, 0x14, -1); break;
    case 7: SetJtState((SLY *)pjt, 0x17, -1); break;
    case 8: SetJtState((SLY *)pjt, 8, -1); break;
    }
}
