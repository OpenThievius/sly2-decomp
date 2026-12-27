// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "script.h"
extern "C" PCMDNODE *PcmdFindScriptLabel(SCRIPT *script, int label)
{
    CListWalk walk(&script->slPcmd);
    PCMDNODE *cmd = (PCMDNODE *)script->slPcmd.pvFirst;
    while (cmd != 0) {
        if (cmd->pcmd.type == PCMDK_Label && cmd->pcmd.oid == label)
            break;
        cmd = cmd->pcmdNext;
    }
    return cmd;
}
