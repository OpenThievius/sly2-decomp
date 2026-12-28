extern "C" int FJumperDone(void *);
extern "C" void SetJumperState(void *, int);
struct ASEGA;
struct ALO;
struct ASEG;
extern "C" void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);

extern "C" void CancelJumper(char *pjumper) {
    if (FJumperDone(pjumper) == 0) {
        SetJumperState(pjumper, 4);
        ApplyAsegToHandle(0, 0, 0.0f, 1.0f, 0, (ASEGA **)(pjumper + 0x38));
    }
}
