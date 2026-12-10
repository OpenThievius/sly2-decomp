#include "cref.h"
#include "gamesave.h"
extern int B_002E65E0;
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" SAVEPATH *PpathVaultFlag(void);
extern "C" CRef RefGetGameSaveValue(SAVEPATH *, SAVEDATA *);
extern "C" void TryAutosave(int *, int);

static inline int GetSaveInt(SAVEPATH *path)
{
    return RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
}

void SetVaultOpen(int open)
{
    char frame[16];
    CStackFrame_Construct(frame);
    SAVEPATH *path = PpathVaultFlag();
    if (path == 0) {
        CStackFrame_Destructor(frame, 2);
        return;
    }
    if (open != 0) {
        int saved = GetSaveInt(path);
        if (saved == 0)
            TryAutosave(&B_002E65E0, 0);
    }
    B_003D4A60.SetBool(path, open != 0);
    CStackFrame_Destructor(frame, 2);
}
