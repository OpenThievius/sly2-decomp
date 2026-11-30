#include "types.h"
#include "memcard.h"
extern "C" int ReadMemcardDirectory(SAVE *, const char *, int, MCFILEINFO *, int *);
extern "C" int FindMemcardFile(SAVE *psave, const char *pchzPath, MCFILEINFO *pinfo)
{
    int found;
    int result = ReadMemcardDirectory(psave, pchzPath, 1, pinfo, &found);
    if (result)
        return result;
    return found == 1 ? 0 : 0xE;
}
