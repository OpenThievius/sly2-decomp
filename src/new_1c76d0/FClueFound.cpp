#include "cref.h"
#include "gamesave.h"
#include "stackframe.h"
#include "savevars.h"
extern "C" {
CRef RefGetGameSaveValue(void *, SAVEDATA *);
}
static inline int GetSaveInt(void *path)
{
    return RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
}
extern "C" int FClueFound(int idClue)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    SAVEPATH *path = PpathClueFlag(idClue);
    if (path == 0) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    int result = GetSaveInt(path);
    CStackFrame_Destructor(frame, 2);
    return result;
}
