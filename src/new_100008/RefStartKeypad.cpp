#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct KEYPAD;
struct PO;
extern "C" void StartKeypad(KEYPAD *pkeypad, PO *ppoThief);

extern "C" CRef RefStartKeypad(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2034};
    BASIC *thief;
    RefSetArgsFromSplice(1, args, aotyp, &thief);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartKeypad((KEYPAD *)object, (PO *)thief);
    return ref;
}
