extern "C" int FJumperDone(void *);
extern "C" void SetJumperState(void *, int);
extern "C" void ApplyAsegToHandle(int, int, int, void *, float, float);

extern "C" void CancelJumper(char *pjumper) {
    if (FJumperDone(pjumper) == 0) {
        SetJumperState(pjumper, 4);
        ApplyAsegToHandle(0, 0, 0, pjumper + 0x38, 0.0f, 1.0f);
    }
}
