#include "sly2.h"
extern "C" {
int CopyScriptValue(int, char *);
int CRef_Destruct(char *);
int SetScriptValueBool(char *, int);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void *RefSetArgsFromSplice__FiP4CRefP4OTYPe(void *pret, int carg, void *aref, void *aotyp, ...);
int RefCallFIsBasicDerivedFrom(int result, int object, int unused, void *args)
{
    char resultRef[0x10] __attribute__((aligned(16)));
    int classId;
    int aotyp = 7;
    RefSetArgsFromSplice__FiP4CRefP4OTYPe(resultRef, 1, args, &aotyp, &classId);
    SetScriptValueBool(resultRef, FIsBasicDerivedFrom((BASIC *)object, classId) != 0);
    CopyScriptValue(result, resultRef);
    CRef_Destruct(resultRef);
    return result;
}
}
