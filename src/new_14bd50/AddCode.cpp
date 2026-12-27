#include "types.h"
#include "buttoncode.h"
extern "C" {
int FFindSlEntry(void *, void *);
struct SL;
void AppendSlEntry(SL *psl, void *pv);
extern int B_002E0CB4;
void AddCode(CODELIST *plist, CODE *pcode)
{
    if (FFindSlEntry(plist, pcode) == 0) {
        AppendSlEntry(plist, pcode);
        if (*pcode->agrfSequence == B_002E0CB4) pcode->igrfMatched = 1; else pcode->igrfMatched = 0;
    }
}
}
