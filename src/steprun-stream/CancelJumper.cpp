struct JUMPER;
#include "types.h"
extern "C" s32 FJumperDone(struct JUMPER *pjumper);
extern "C" void SetJumperState(JUMPER *pjumper, int js);
struct ASEGA;
struct ALO;
struct ASEG;
extern "C" void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);

extern "C" void CancelJumper(char *pjumper) {
    if (FJumperDone((JUMPER *)pjumper) == 0) {
        SetJumperState((JUMPER *)pjumper, 4);
        ApplyAsegToHandle(0, 0, 0.0f, 1.0f, 0, (ASEGA **)(pjumper + 0x38));
    }
}
