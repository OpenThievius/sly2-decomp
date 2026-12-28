// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "stackframe.h"
#include "savevars.h"
extern "C" {
int CcluesFound(void);
extern SW g_sw;
}
/* Stores a clue's found flag in the save and refreshes the world's count of found clues. */
extern "C" void SetClueFound(int idClue, int fFound)
{
    char frame[16];
    CStackFrame_Construct(frame);
    SAVEPATH *path = PpathClueFlag(idClue);
    if (path == 0) {
        CStackFrame_Destructor(frame, 2);
        return;
    }
    g_savedata.SetBool(path, fFound != 0);
    g_sw.cclueFound = CcluesFound();
    CStackFrame_Destructor(frame, 2);
}
