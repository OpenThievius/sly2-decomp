#include "cref.h"
#include "gamesave.h"
struct SAVEPATH { int csym; short *asym; };
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
SAVEPATH *PpathClueFlag(int);
CRef RefGetGameSaveValue(void *, SAVEDATA *);
}
static inline int GetSaveInt_1C7BB8(void *path)
{
    int n = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
    return n;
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
    int result = GetSaveInt_1C7BB8(path);
    CStackFrame_Destructor(frame, 2);
    return result;
}
