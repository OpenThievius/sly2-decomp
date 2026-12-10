// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
SAVEPATH *PpathClueFlag(int);
int CcluesFound(void);
extern SW B_003DD490;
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
    B_003D4A60.SetBool(path, fFound != 0);
    B_003DD490.cclueFound = CcluesFound();
    CStackFrame_Destructor(frame, 2);
}
