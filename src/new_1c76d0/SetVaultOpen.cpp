#include "memcard.h"
#include "cref.h"
#include "gamesave.h"
#include "stackframe.h"
#include "savevars.h"
extern SAVE g_save;
extern "C" void TryAutosave(SAVE *save, int force);

static inline int GetSaveInt(SAVEPATH *path)
{
    return RefGetGameSaveValue(path, &g_savedata).m_tag.m_n;
}

extern "C" void SetVaultOpen(int open)
{
    char frame[16];
    CStackFrame_Construct(frame);
    SAVEPATH *path = PpathVaultFlag();
    if (path == 0) {
        CStackFrame_Destructor(frame, 2);
        return;
    }
    if (open != 0) {
        if (GetSaveInt(path) == 0)
            TryAutosave(&g_save, 0);
    }
    g_savedata.SetBool(path, open != 0);
    CStackFrame_Destructor(frame, 2);
}
