// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
extern "C" int GetBentleyMode(BENTLEY *pbentley)
{
    switch (pbentley->state) {
    case 0: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 3;
    case 9: return 4;
    case 10: return 5;
    case 11: return 6;
    case 12: return 7;
    case 13: return 8;
    }
    return -1;
}
