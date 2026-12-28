#include "types.h"
extern "C" void GetLanguageSet(int *languageCount, s32 **pailanguage);
extern "C" int GetLanguageCount()
{
    int languageCount;
    GetLanguageSet(&languageCount, 0);
    return languageCount;
}
