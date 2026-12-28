// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
struct SW;
extern "C" SW g_sw;
extern "C" const char *PchzStringFromId(SW *psw, int id);
extern "C" const char *PchzReconPrompt(BINOCRECON *pbinocrecon)
{
    if (pbinocrecon->sidB == -1) return 0;
    return PchzStringFromId(&g_sw, pbinocrecon->sidB);
}
